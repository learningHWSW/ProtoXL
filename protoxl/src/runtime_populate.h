#pragma once

#include "workload.h"
#include <vector>
#include <cstring>
#include <string>

/*
 * Lane-aware PIR emission.
 * ------------------------
 * Each helper advances the cursor identically on every pass; only the stores
 * are gated. Header lanes (field id, submessage markers, string / packed
 * lengths) are emitted on PIR_PASS_HEADER|ALL, payload lanes on
 * PIR_PASS_DATA|ALL. Block sync flags go to the separate flag buffer and are
 * published by pir_advance() on the data pass only. See PirPass in workload.h.
 */

// A 16-byte slot whose header lane holds `header_id` and whose payload lane is unused.
inline void write_hdr_slot(Cursor& c, uint32_t header_id) {
    if (pir_write_header(c)) {
        uint64_t h = 0;
        std::memcpy(&h, &header_id, 4);
        std::memcpy(c.ptr, &h, 8);
    }
    pir_advance(c, 16);
}

// A 16-byte slot whose header lane holds `header_id` packed with a 32-bit
// length (string byte count or packed-array element count) in its upper word.
inline void write_len_slot(Cursor& c, uint32_t header_id, uint32_t len) {
    if (pir_write_header(c)) {
        uint64_t h = 0;
        std::memcpy(&h, &header_id, 4);
        std::memcpy((uint8_t*)&h + 4, &len, 4);
        std::memcpy(c.ptr, &h, 8);
    }
    pir_advance(c, 16);
}

template <typename T>
inline void write_val_to_pir(Cursor& c, uint32_t header_id, const T& val) {
    if (pir_write_header(c)) {
        uint64_t h = 0;
        std::memcpy(&h, &header_id, 4);
        std::memcpy(c.ptr, &h, 8);
    }
    if (pir_write_data(c)) {
        uint64_t payload = 0;
        std::memcpy(&payload, &val, sizeof(T));
        std::memcpy(c.ptr + 8, &payload, 8);
    }
    pir_advance(c, 16);
}

// Two packed elements per 16-byte slot; both lanes are payload.
template <typename T>
inline void write_packed_pair(Cursor& c, const T& a, const T& b) {
    if (pir_write_data(c)) {
        uint64_t val_a = 0, val_b = 0;
        std::memcpy(&val_a, &a, sizeof(T));
        std::memcpy(&val_b, &b, sizeof(T));
        std::memcpy(c.ptr, &val_a, 8);
        std::memcpy(c.ptr + 8, &val_b, 8);
    }
    pir_advance(c, 16);
}

// Odd trailing element: occupies a full slot but only the low lane is written.
template <typename T>
inline void write_packed_tail(Cursor& c, const T& a) {
    if (pir_write_data(c)) {
        uint64_t val_a = 0;
        std::memcpy(&val_a, &a, sizeof(T));
        std::memcpy(c.ptr, &val_a, 8);
    }
    pir_advance(c, 16);
}

// Terminator slot closing a packed array: clears the start bit, sets the end bit.
inline void write_packed_end(Cursor& c, uint32_t header_id) {
    write_hdr_slot(c, (header_id & ~(1u << 24)) | (1u << 25));
}

// String / bytes body: length-prefixed header slot, payload bytes, 16-byte pad.
inline void write_str_to_pir(Cursor& c, uint32_t header_id, const char* data, size_t len) {
    write_len_slot(c, header_id, (uint32_t)len);
    if (len > 0) {
        copy_with_flags(c, data, len);
        size_t pad = ((len + 15) / 16) * 16 - len;
        if (pad > 0) pir_advance(c, pad);
    }
}

// Packed array body shared by every element width.
template <typename VecT>
inline void write_packed_to_pir(Cursor& c, uint32_t header_id, const VecT& arr) {
    write_len_slot(c, header_id, (uint32_t)arr.size());
    size_t i = 0;
    for (; i + 1 < arr.size(); i += 2) {
        typename VecT::value_type a = arr[i];
        typename VecT::value_type b = arr[i + 1];
        write_packed_pair(c, a, b);
    }
    if (i < arr.size()) {
        typename VecT::value_type a = arr[i];
        write_packed_tail(c, a);
    }
    write_packed_end(c, header_id);
}

inline void runtime_populate_pir(Cursor& c, const std::vector<FieldEntry>& table, const void* base_obj) {
    #define FIELD_ADDR(type) reinterpret_cast<const type*>((const uint8_t*)base_obj + entry.offset)

    for (const auto& entry : table) {
        switch (entry.type) {
            case FT_SUBMSG_START:
            case FT_SUBMSG_END:
                write_hdr_slot(c, entry.header);
                break;

            case FT_INT32: write_val_to_pir(c, entry.header, *FIELD_ADDR(int32_t)); break;
            case FT_INT64: write_val_to_pir(c, entry.header, *FIELD_ADDR(int64_t)); break;
            case FT_UINT32: write_val_to_pir(c, entry.header, *FIELD_ADDR(uint32_t)); break;
            case FT_UINT64: write_val_to_pir(c, entry.header, *FIELD_ADDR(uint64_t)); break;
            case FT_SINT32: write_val_to_pir(c, entry.header, *FIELD_ADDR(int32_t)); break;
            case FT_SINT64: write_val_to_pir(c, entry.header, *FIELD_ADDR(int64_t)); break;
            case FT_BOOL: write_val_to_pir(c, entry.header, *FIELD_ADDR(bool)); break;
            case FT_DOUBLE: write_val_to_pir(c, entry.header, *FIELD_ADDR(double)); break;
            case FT_FLOAT: write_val_to_pir(c, entry.header, *FIELD_ADDR(float)); break;
            case FT_FIXED64: write_val_to_pir(c, entry.header, *FIELD_ADDR(uint64_t)); break;
            case FT_SFIXED64: write_val_to_pir(c, entry.header, *FIELD_ADDR(int64_t)); break;
            case FT_FIXED32: write_val_to_pir(c, entry.header, *FIELD_ADDR(uint32_t)); break;
            case FT_SFIXED32: write_val_to_pir(c, entry.header, *FIELD_ADDR(int32_t)); break;

            case FT_STRING:
            case FT_BYTES: {
                const std::string* s = FIELD_ADDR(std::string);
                write_str_to_pir(c, entry.header, s->data(), s->size());
                break;
            }
            case FT_REPEATED_STRING:
            case FT_REPEATED_BYTES: {
                const std::vector<std::string>* vec = FIELD_ADDR(std::vector<std::string>);
                for (const auto& str : *vec) {
                    write_str_to_pir(c, entry.header, str.data(), str.size());
                }
                break;
            }

            case FT_INT32_PACKED:
            case FT_UINT32_PACKED:
            case FT_SINT32_PACKED:
            case FT_FIXED32_PACKED:
            case FT_SFIXED32_PACKED:
            case FT_FLOAT_PACKED:
                write_packed_to_pir(c, entry.header, *FIELD_ADDR(std::vector<uint32_t>));
                break;

            case FT_ENUM_PACKED:
                // repeated enum → packed varint; read elements as int32_t (4-byte enum layout)
                write_packed_to_pir(c, entry.header, *FIELD_ADDR(std::vector<int32_t>));
                break;

            case FT_INT64_PACKED:
            case FT_UINT64_PACKED:
            case FT_SINT64_PACKED:
            case FT_FIXED64_PACKED:
            case FT_SFIXED64_PACKED:
            case FT_DOUBLE_PACKED:
                write_packed_to_pir(c, entry.header, *FIELD_ADDR(std::vector<uint64_t>));
                break;

            case FT_BOOL_PACKED:
                write_packed_to_pir(c, entry.header, *FIELD_ADDR(std::vector<bool>));
                break;

            case FT_REPEATED_SUBMSG:
                break;
        }
    }
}
