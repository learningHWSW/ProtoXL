
#pragma once
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <iostream>

enum PFType : uint8_t { PF_VARINT = 0, PF_LEN = 1 };

class FPGA_Friendly_Product {
public:
    static constexpr size_t BLOCK_SIZE      = 32;
    static constexpr size_t HEADER_OFFSET   = 8;
    static constexpr size_t INITIAL_ALLOC_SIZE = 11264;
    static constexpr size_t DEFAULT_GF      = 10;

    static constexpr uint64_t header_for_f1 = 16974337ULL;
    static constexpr uint64_t header_for_f2 = 33751553ULL;
    static constexpr uint64_t header_for_f3 = 50528769ULL;
    static constexpr uint64_t header_for_f4 = 67305985ULL;
    static constexpr uint64_t header_for_f5 = 84083201ULL;
    static constexpr uint64_t header_for_f6 = 100860417ULL;
    static constexpr uint64_t header_for_f7 = 117637633ULL;
    static constexpr uint64_t header_for_f8 = 134414849ULL;
    static constexpr uint64_t header_for_f9 = 151192065ULL;
    static constexpr uint64_t header_for_f10 = 167969281ULL;

    struct DynBuf {
        uint8_t* data = nullptr;
        size_t size = 0;
        size_t capacity = 0;
        size_t growth_factor = DEFAULT_GF;

        DynBuf(size_t gf, size_t init_cap) : capacity(init_cap), growth_factor(gf) {
            data = new uint8_t[capacity];
        }
        ~DynBuf() { delete[] data; }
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
            if (size > 0) {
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

        if (ro + aligned_size > flat_buf.capacity) {
            flat_buf.reserve(ro + aligned_size);
            cursor = flat_buf.data + tmp_off;
        }

       uint64_t head = header_for_f1;
        uint32_t t_len = (uint32_t)total_payload_size;
        // Shift 40 bits = Byte 5 start
        head |= ((uint64_t)(t_len & 0xFFFF) << 40);

       memcpy(&flat_buf.data[ro], &head, 8);

        memcpy(&flat_buf.data[ro + HEADER_OFFSET], vals.data(), total_payload_size);

        cursor += aligned_size;
    }

    // [Repeated int64] Field: f2
    void set_f2(const std::vector<int64_t>& vals) {
        size_t item_size = 8;
        size_t total_payload_size = vals.size() * item_size;

        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + total_payload_size;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;

        if (ro + aligned_size > flat_buf.capacity) {
            flat_buf.reserve(ro + aligned_size);
            cursor = flat_buf.data + tmp_off;
        }

       uint64_t head = header_for_f2;
        uint32_t t_len = (uint32_t)total_payload_size;
        // Shift 40 bits = Byte 5 start
        head |= ((uint64_t)(t_len & 0xFFFF) << 40);

       memcpy(&flat_buf.data[ro], &head, 8);

        memcpy(&flat_buf.data[ro + HEADER_OFFSET], vals.data(), total_payload_size);

        cursor += aligned_size;
    }

    // [Repeated int64] Field: f3
    void set_f3(const std::vector<int64_t>& vals) {
        size_t item_size = 8;
        size_t total_payload_size = vals.size() * item_size;

        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + total_payload_size;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;

        if (ro + aligned_size > flat_buf.capacity) {
            flat_buf.reserve(ro + aligned_size);
            cursor = flat_buf.data + tmp_off;
        }

       uint64_t head = header_for_f3;
        uint32_t t_len = (uint32_t)total_payload_size;
        // Shift 40 bits = Byte 5 start
        head |= ((uint64_t)(t_len & 0xFFFF) << 40);

       memcpy(&flat_buf.data[ro], &head, 8);

        memcpy(&flat_buf.data[ro + HEADER_OFFSET], vals.data(), total_payload_size);

        cursor += aligned_size;
    }

    // [Repeated int64] Field: f4
    void set_f4(const std::vector<int64_t>& vals) {
        size_t item_size = 8;
        size_t total_payload_size = vals.size() * item_size;

        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + total_payload_size;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;

        if (ro + aligned_size > flat_buf.capacity) {
            flat_buf.reserve(ro + aligned_size);
            cursor = flat_buf.data + tmp_off;
        }

       uint64_t head = header_for_f4;
        uint32_t t_len = (uint32_t)total_payload_size;
        // Shift 40 bits = Byte 5 start
        head |= ((uint64_t)(t_len & 0xFFFF) << 40);

       memcpy(&flat_buf.data[ro], &head, 8);

        memcpy(&flat_buf.data[ro + HEADER_OFFSET], vals.data(), total_payload_size);

        cursor += aligned_size;
    }

    // [Repeated int64] Field: f5
    void set_f5(const std::vector<int64_t>& vals) {
        size_t item_size = 8;
        size_t total_payload_size = vals.size() * item_size;

        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + total_payload_size;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;

        if (ro + aligned_size > flat_buf.capacity) {
            flat_buf.reserve(ro + aligned_size);
            cursor = flat_buf.data + tmp_off;
        }

       uint64_t head = header_for_f5;
        uint32_t t_len = (uint32_t)total_payload_size;
        // Shift 40 bits = Byte 5 start
        head |= ((uint64_t)(t_len & 0xFFFF) << 40);

       memcpy(&flat_buf.data[ro], &head, 8);

        memcpy(&flat_buf.data[ro + HEADER_OFFSET], vals.data(), total_payload_size);

        cursor += aligned_size;
    }

    // [Repeated int64] Field: f6
    void set_f6(const std::vector<int64_t>& vals) {
        size_t item_size = 8;
        size_t total_payload_size = vals.size() * item_size;

        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + total_payload_size;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;

        if (ro + aligned_size > flat_buf.capacity) {
            flat_buf.reserve(ro + aligned_size);
            cursor = flat_buf.data + tmp_off;
        }

       uint64_t head = header_for_f6;
        uint32_t t_len = (uint32_t)total_payload_size;
        // Shift 40 bits = Byte 5 start
        head |= ((uint64_t)(t_len & 0xFFFF) << 40);

       memcpy(&flat_buf.data[ro], &head, 8);

        memcpy(&flat_buf.data[ro + HEADER_OFFSET], vals.data(), total_payload_size);

        cursor += aligned_size;
    }

    // [Repeated int64] Field: f7
    void set_f7(const std::vector<int64_t>& vals) {
        size_t item_size = 8;
        size_t total_payload_size = vals.size() * item_size;

        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + total_payload_size;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;

        if (ro + aligned_size > flat_buf.capacity) {
            flat_buf.reserve(ro + aligned_size);
            cursor = flat_buf.data + tmp_off;
        }

       uint64_t head = header_for_f7;
        uint32_t t_len = (uint32_t)total_payload_size;
        // Shift 40 bits = Byte 5 start
        head |= ((uint64_t)(t_len & 0xFFFF) << 40);

       memcpy(&flat_buf.data[ro], &head, 8);

        memcpy(&flat_buf.data[ro + HEADER_OFFSET], vals.data(), total_payload_size);

        cursor += aligned_size;
    }

    // [Repeated int64] Field: f8
    void set_f8(const std::vector<int64_t>& vals) {
        size_t item_size = 8;
        size_t total_payload_size = vals.size() * item_size;

        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + total_payload_size;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;

        if (ro + aligned_size > flat_buf.capacity) {
            flat_buf.reserve(ro + aligned_size);
            cursor = flat_buf.data + tmp_off;
        }

       uint64_t head = header_for_f8;
        uint32_t t_len = (uint32_t)total_payload_size;
        // Shift 40 bits = Byte 5 start
        head |= ((uint64_t)(t_len & 0xFFFF) << 40);

       memcpy(&flat_buf.data[ro], &head, 8);

        memcpy(&flat_buf.data[ro + HEADER_OFFSET], vals.data(), total_payload_size);

        cursor += aligned_size;
    }

    // [Repeated int64] Field: f9
    void set_f9(const std::vector<int64_t>& vals) {
        size_t item_size = 8;
        size_t total_payload_size = vals.size() * item_size;

        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + total_payload_size;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;

        if (ro + aligned_size > flat_buf.capacity) {
            flat_buf.reserve(ro + aligned_size);
            cursor = flat_buf.data + tmp_off;
        }

       uint64_t head = header_for_f9;
        uint32_t t_len = (uint32_t)total_payload_size;
        // Shift 40 bits = Byte 5 start
        head |= ((uint64_t)(t_len & 0xFFFF) << 40);

       memcpy(&flat_buf.data[ro], &head, 8);

        memcpy(&flat_buf.data[ro + HEADER_OFFSET], vals.data(), total_payload_size);

        cursor += aligned_size;
    }

    // [Repeated int64] Field: f10
    void set_f10(const std::vector<int64_t>& vals) {
        size_t item_size = 8;
        size_t total_payload_size = vals.size() * item_size;

        tmp_off = cursor - flat_buf.data;
        size_t ro = tmp_off;
        size_t needed_size = HEADER_OFFSET + total_payload_size;
        size_t aligned_size = ((needed_size + (BLOCK_SIZE - 1)) / BLOCK_SIZE) * BLOCK_SIZE;

        if (ro + aligned_size > flat_buf.capacity) {
            flat_buf.reserve(ro + aligned_size);
            cursor = flat_buf.data + tmp_off;
        }

       uint64_t head = header_for_f10;
        uint32_t t_len = (uint32_t)total_payload_size;
        // Shift 40 bits = Byte 5 start
        head |= ((uint64_t)(t_len & 0xFFFF) << 40);

       memcpy(&flat_buf.data[ro], &head, 8);

        memcpy(&flat_buf.data[ro + HEADER_OFFSET], vals.data(), total_payload_size);

        cursor += aligned_size;
    }

    void print_stats() const {
        printf("=== Stats for Product ===\n");
        printf("    [Memory] Capacity      : %zu bytes\n", flat_buf.capacity);
        printf("    [Memory] Used Size     : %zu bytes\n", (size_t)(cursor - flat_buf.data));
        printf("========================================\n");
    }

    const uint8_t* data() const { return flat_buf.data; }
    size_t size() const { return cursor - flat_buf.data; }
    size_t total_blocks() const {
        return ((cursor - flat_buf.data) / BLOCK_SIZE);
    }
};