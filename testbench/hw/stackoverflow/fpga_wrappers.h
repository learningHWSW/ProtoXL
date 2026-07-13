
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

class FPGA_Friendly_M28 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M28() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M4 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M4() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M1 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M1() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M15 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M15() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M7 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M7() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M29 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M29() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M12 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M12() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M27 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M27() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M10 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M10() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M26 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M26() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M31 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M31() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M20 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M20() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M5 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M5() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M11 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M11() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M14 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M14() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M16 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M16() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M19 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M19() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M17 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M17() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M6 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M6() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M24 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M24() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M13 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M13() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M2 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M2() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M8 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M8() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M32 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M32() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M23 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M23() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M18 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M18() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M25 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M25() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M9 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M9() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M21 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M21() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M22 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M22() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M3 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M3() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
};
class FPGA_Friendly_M30 {
public:
    static constexpr uint32_t header_for_question_id = 305U;
    static constexpr uint32_t header_packed_start_question_id = 83886385U;
    static constexpr uint32_t header_end_question_id   = 100663601U;
    static constexpr uint32_t header_for_title = 517U;
    static constexpr uint32_t header_for_body = 773U;
    static constexpr uint32_t header_for_tags = 1029U;
    static constexpr uint32_t header_for_programming_language = 1285U;
    static constexpr uint32_t header_for_creation_date = 1541U;
    static constexpr uint32_t header_for_score = 1825U;
    static constexpr uint32_t header_packed_start_score = 83887905U;
    static constexpr uint32_t header_end_score   = 100665121U;

    std::vector<uint64_t> header_question_id;
    std::vector<uint64_t> header_title;
    std::vector<uint64_t> header_body;
    std::vector<uint64_t> header_tags;
    std::vector<uint64_t> header_programming_language;
    std::vector<uint64_t> header_creation_date;
    std::vector<uint64_t> header_score;

    FPGA_Friendly_M30() { reserve_static_fields(); }
    void reserve_static_fields() {
    }

    void reserve_question_id(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_question_id(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_question_id; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            int64_t tmp_b = static_cast<int64_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int64_t tmp_a = static_cast<int64_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int64_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_question_id; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
    }
    void reserve_title(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_title; std::memcpy(&h, &id, 4);
        header_title.assign(count, h);
    }
    inline void fill_title(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_title[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_body(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_body; std::memcpy(&h, &id, 4);
        header_body.assign(count, h);
    }
    inline void fill_body(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_body[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_tags(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_tags; std::memcpy(&h, &id, 4);
        header_tags.assign(count, h);
    }
    inline void fill_tags(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_tags[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_programming_language(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_programming_language; std::memcpy(&h, &id, 4);
        header_programming_language.assign(count, h);
    }
    inline void fill_programming_language(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_programming_language[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_creation_date(size_t count) {
        uint64_t h = 0; uint32_t id = header_for_creation_date; std::memcpy(&h, &id, 4);
        header_creation_date.assign(count, h);
    }
    inline void fill_creation_date(Cursor& c, const std::string& s, int idx) {
        uint64_t h = header_creation_date[idx];
        size_t len = s.size();
        std::memcpy(c.ptr, &h, 8);
        uint32_t l32=(uint32_t)len; std::memcpy(c.ptr+4, &l32, 4);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        if (len > 0) {
            copy_with_flags(c, s.data(), len);
            size_t align = ((len+15)/16)*16;
            size_t pad = align - len;
            if (pad > 0) 
        {
            c.ptr += pad;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
    }
    void reserve_score(size_t count) { /* Packed by default */ }
    template <typename T>
    inline void fill_packed_score(Cursor& c, const std::vector<T>& arr) {
        if (arr.empty()) return;
        // Pack data chunks into 16B aligned blocks.
        // Critical for combining multiple messages into a single PCIe transfer.
        uint64_t h = 0; uint32_t id = header_packed_start_score; std::memcpy(&h, &id, 4);
        uint32_t len = arr.size(); std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        size_t i = 0;
        for (; i + 1 < arr.size(); i += 2) {
            uint64_t val_a = 0; uint64_t val_b = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            int32_t tmp_b = static_cast<int32_t>(arr[i+1]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(&val_b, &tmp_b, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);
            std::memcpy(c.ptr + 8, &val_b, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        if (i < arr.size()) { 
            uint64_t val_a = 0;
            int32_t tmp_a = static_cast<int32_t>(arr[i]);
            std::memcpy(&val_a, &tmp_a, sizeof(int32_t));
            std::memcpy(c.ptr, &val_a, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
                c.ptr = c.base_ptr + (blk + 1) * BLOCK_SIZE;
            }
        }
        }
        uint64_t end_h = 0; uint32_t end_id = header_end_score; std::memcpy(&end_h, &end_id, 4);
        std::memcpy(c.ptr, &end_h, 8);

        {
            c.ptr += 16;
            if (((c.ptr - c.base_ptr) & (BLOCK_SIZE - 1)) >= FLAG_OFFSET) {
                size_t blk = (c.ptr - c.base_ptr) >> 14;
                publish_flag(c.base_ptr, blk * BLOCK_SIZE + FLAG_OFFSET, 1);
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
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M2(Cursor& c, FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M3(Cursor& c, FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M4(Cursor& c, FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M5(Cursor& c, FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M6(Cursor& c, FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M7(Cursor& c, FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M8(Cursor& c, FPGA_Friendly_M8& wrapper, const RawData_M8& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M9(Cursor& c, FPGA_Friendly_M9& wrapper, const RawData_M9& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M10(Cursor& c, FPGA_Friendly_M10& wrapper, const RawData_M10& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M11(Cursor& c, FPGA_Friendly_M11& wrapper, const RawData_M11& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M12(Cursor& c, FPGA_Friendly_M12& wrapper, const RawData_M12& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M13(Cursor& c, FPGA_Friendly_M13& wrapper, const RawData_M13& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M14(Cursor& c, FPGA_Friendly_M14& wrapper, const RawData_M14& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M15(Cursor& c, FPGA_Friendly_M15& wrapper, const RawData_M15& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M16(Cursor& c, FPGA_Friendly_M16& wrapper, const RawData_M16& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M17(Cursor& c, FPGA_Friendly_M17& wrapper, const RawData_M17& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M18(Cursor& c, FPGA_Friendly_M18& wrapper, const RawData_M18& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M19(Cursor& c, FPGA_Friendly_M19& wrapper, const RawData_M19& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M20(Cursor& c, FPGA_Friendly_M20& wrapper, const RawData_M20& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M21(Cursor& c, FPGA_Friendly_M21& wrapper, const RawData_M21& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M22(Cursor& c, FPGA_Friendly_M22& wrapper, const RawData_M22& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M23(Cursor& c, FPGA_Friendly_M23& wrapper, const RawData_M23& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M24(Cursor& c, FPGA_Friendly_M24& wrapper, const RawData_M24& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M25(Cursor& c, FPGA_Friendly_M25& wrapper, const RawData_M25& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M26(Cursor& c, FPGA_Friendly_M26& wrapper, const RawData_M26& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M27(Cursor& c, FPGA_Friendly_M27& wrapper, const RawData_M27& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M28(Cursor& c, FPGA_Friendly_M28& wrapper, const RawData_M28& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M29(Cursor& c, FPGA_Friendly_M29& wrapper, const RawData_M29& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M30(Cursor& c, FPGA_Friendly_M30& wrapper, const RawData_M30& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M31(Cursor& c, FPGA_Friendly_M31& wrapper, const RawData_M31& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

inline void run_fill_M32(Cursor& c, FPGA_Friendly_M32& wrapper, const RawData_M32& raw) {
    wrapper.fill_packed_question_id(c, raw.question_id);
    for(size_t i = 0; i < raw.title.size(); ++i) wrapper.fill_title(c, raw.title[i], i);
    for(size_t i = 0; i < raw.body.size(); ++i) wrapper.fill_body(c, raw.body[i], i);
    for(size_t i = 0; i < raw.tags.size(); ++i) wrapper.fill_tags(c, raw.tags[i], i);
    for(size_t i = 0; i < raw.programming_language.size(); ++i) wrapper.fill_programming_language(c, raw.programming_language[i], i);
    for(size_t i = 0; i < raw.creation_date.size(); ++i) wrapper.fill_creation_date(c, raw.creation_date[i], i);
    wrapper.fill_packed_score(c, raw.score);
}

