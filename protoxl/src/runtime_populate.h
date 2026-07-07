#pragma once

#include "workload.h"
#include <vector>
#include <cstring>
#include <string>

template <typename T>
inline void write_val_to_pir(Cursor& c, uint32_t header_id, const T& val) {
    uint64_t h = 0; 
    std::memcpy(&h, &header_id, 4);
    std::memcpy(c.ptr, &h, 8);
    
    uint64_t payload = 0;
    std::memcpy(&payload, &val, sizeof(T));
    std::memcpy(c.ptr + 8, &payload, 8);
    
    c.ptr += 16;
    {
        size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
        if (new_blk > c.current_block_idx) {
            publish_flag(c.flags_ptr, c.current_block_idx, 1);
            c.current_block_idx = new_blk;
        }
    }
}

inline void runtime_populate_pir(Cursor& c, const std::vector<FieldEntry>& table, const void* base_obj) {
    #define FIELD_ADDR(type) reinterpret_cast<const type*>((const uint8_t*)base_obj + entry.offset)
    
    for (const auto& entry : table) {
        switch (entry.type) {
            case FT_SUBMSG_START:
            case FT_SUBMSG_END: {
                uint64_t h = 0; 
                std::memcpy(&h, &entry.header, 4);
                std::memcpy(c.ptr, &h, 8);
                c.ptr += 16;
                {
                    size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                    if (new_blk > c.current_block_idx) {
                        publish_flag(c.flags_ptr, c.current_block_idx, 1);
                        c.current_block_idx = new_blk;
                    }
                }
                break;
            }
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
                uint64_t h = 0; 
                std::memcpy(&h, &entry.header, 4);
                size_t len = s->size();
                std::memcpy(c.ptr, &h, 8);
                uint32_t l32 = (uint32_t)len; 
                std::memcpy(c.ptr+4, &l32, 4);
                
                c.ptr += 16;
                {
                    size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                    if (new_blk > c.current_block_idx) {
                        publish_flag(c.flags_ptr, c.current_block_idx, 1);
                        c.current_block_idx = new_blk;
                    }
                }
                
                if (len > 0) {
                    copy_with_flags(c, s->data(), len);
                    size_t align = ((len+15)/16)*16;
                    size_t pad = align - len;
                    if (pad > 0) {
                        c.ptr += pad;
                    }
                    {

                        size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;

                        if (new_blk > c.current_block_idx) {

                            publish_flag(c.flags_ptr, c.current_block_idx, 1);

                            c.current_block_idx = new_blk;

                        }

                    }
                }
                break;
            }
            case FT_REPEATED_STRING:
            case FT_REPEATED_BYTES: {
                const std::vector<std::string>* vec = FIELD_ADDR(std::vector<std::string>);
                for (const auto& str : *vec) {
                    uint64_t h = 0; 
                    std::memcpy(&h, &entry.header, 4);
                    size_t len = str.size();
                    std::memcpy(c.ptr, &h, 8);
                    uint32_t l32 = (uint32_t)len; 
                    std::memcpy(c.ptr+4, &l32, 4);
                    
                    c.ptr += 16;
                    {

                        size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;

                        if (new_blk > c.current_block_idx) {

                            publish_flag(c.flags_ptr, c.current_block_idx, 1);

                            c.current_block_idx = new_blk;

                        }

                    }
                    
                    if (len > 0) {
                        copy_with_flags(c, str.data(), len);
                        size_t align = ((len+15)/16)*16;
                        size_t pad = align - len;
                        if (pad > 0) {
                            c.ptr += pad;
                        }
                        {

                            size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;

                            if (new_blk > c.current_block_idx) {

                                publish_flag(c.flags_ptr, c.current_block_idx, 1);

                                c.current_block_idx = new_blk;

                            }

                        }
                    }
                }
                break;
            }
            
            case FT_INT32_PACKED:
            case FT_UINT32_PACKED:
            case FT_SINT32_PACKED:
            case FT_FIXED32_PACKED:
            case FT_SFIXED32_PACKED:
            case FT_FLOAT_PACKED: {
                const std::vector<uint32_t>* arr = FIELD_ADDR(std::vector<uint32_t>);
                uint64_t h = 0; 
                std::memcpy(&h, &entry.header, 4);
                uint32_t len = arr->size(); 
                std::memcpy((uint8_t*)&h + 4, &len, 4);
                std::memcpy(c.ptr, &h, 8);
                c.ptr += 16;
                {
                    size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                    if (new_blk > c.current_block_idx) {
                        publish_flag(c.flags_ptr, c.current_block_idx, 1);
                        c.current_block_idx = new_blk;
                    }
                }
                size_t i = 0;
                for (; i + 1 < arr->size(); i += 2) {
                    uint64_t val_a = 0; uint64_t val_b = 0;
                    uint32_t tmp_a = (*arr)[i];
                    uint32_t tmp_b = (*arr)[i+1];
                    std::memcpy(&val_a, &tmp_a, 4);
                    std::memcpy(&val_b, &tmp_b, 4);
                    std::memcpy(c.ptr, &val_a, 8);
                    std::memcpy(c.ptr + 8, &val_b, 8);
                    c.ptr += 16;
                    {

                        size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;

                        if (new_blk > c.current_block_idx) {

                            publish_flag(c.flags_ptr, c.current_block_idx, 1);

                            c.current_block_idx = new_blk;

                        }

                    }
                }
                if (i < arr->size()) { 
                    uint64_t val_a = 0;
                    uint32_t tmp_a = (*arr)[i];
                    std::memcpy(&val_a, &tmp_a, 4);
                    std::memcpy(c.ptr, &val_a, 8);
                    c.ptr += 16;
                    {

                        size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;

                        if (new_blk > c.current_block_idx) {

                            publish_flag(c.flags_ptr, c.current_block_idx, 1);

                            c.current_block_idx = new_blk;

                        }

                    }
                }
                uint64_t end_h = 0; 
                uint32_t end_id = (entry.header & ~(1<<24)) | (1<<25);
                std::memcpy(&end_h, &end_id, 4);
                std::memcpy(c.ptr, &end_h, 8);
                c.ptr += 16;
                {
                    size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                    if (new_blk > c.current_block_idx) {
                        publish_flag(c.flags_ptr, c.current_block_idx, 1);
                        c.current_block_idx = new_blk;
                    }
                }
                break;
            }
            case FT_ENUM_PACKED: {
                // repeated enum → packed varint; read elements as int32_t (4-byte enum layout)
                const std::vector<int32_t>* arr = FIELD_ADDR(std::vector<int32_t>);
                uint64_t h = 0;
                std::memcpy(&h, &entry.header, 4);
                uint32_t len = (uint32_t)arr->size();
                std::memcpy((uint8_t*)&h + 4, &len, 4);
                std::memcpy(c.ptr, &h, 8);
                c.ptr += 16;
                {
                    size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                    if (new_blk > c.current_block_idx) {
                        publish_flag(c.flags_ptr, c.current_block_idx, 1);
                        c.current_block_idx = new_blk;
                    }
                }
                size_t i = 0;
                for (; i + 1 < arr->size(); i += 2) {
                    uint64_t val_a = 0; uint64_t val_b = 0;
                    int32_t tmp_a = (*arr)[i];
                    int32_t tmp_b = (*arr)[i+1];
                    std::memcpy(&val_a, &tmp_a, 4);
                    std::memcpy(&val_b, &tmp_b, 4);
                    std::memcpy(c.ptr, &val_a, 8);
                    std::memcpy(c.ptr + 8, &val_b, 8);
                    c.ptr += 16;
                    {

                        size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;

                        if (new_blk > c.current_block_idx) {

                            publish_flag(c.flags_ptr, c.current_block_idx, 1);

                            c.current_block_idx = new_blk;

                        }

                    }
                }
                if (i < arr->size()) {
                    uint64_t val_a = 0;
                    int32_t tmp_a = (*arr)[i];
                    std::memcpy(&val_a, &tmp_a, 4);
                    std::memcpy(c.ptr, &val_a, 8);
                    c.ptr += 16;
                    {

                        size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;

                        if (new_blk > c.current_block_idx) {

                            publish_flag(c.flags_ptr, c.current_block_idx, 1);

                            c.current_block_idx = new_blk;

                        }

                    }
                }
                uint64_t end_h = 0;
                uint32_t end_id = (entry.header & ~(1<<24)) | (1<<25);
                std::memcpy(&end_h, &end_id, 4);
                std::memcpy(c.ptr, &end_h, 8);
                c.ptr += 16;
                {
                    size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                    if (new_blk > c.current_block_idx) {
                        publish_flag(c.flags_ptr, c.current_block_idx, 1);
                        c.current_block_idx = new_blk;
                    }
                }
                break;
            }
            case FT_INT64_PACKED:

            case FT_UINT64_PACKED:
            case FT_SINT64_PACKED:
            case FT_FIXED64_PACKED:
            case FT_SFIXED64_PACKED:
            case FT_DOUBLE_PACKED: {
                const std::vector<uint64_t>* arr = FIELD_ADDR(std::vector<uint64_t>);
                uint64_t h = 0; 
                std::memcpy(&h, &entry.header, 4);
                uint32_t len = arr->size(); 
                std::memcpy((uint8_t*)&h + 4, &len, 4);
                std::memcpy(c.ptr, &h, 8);
                c.ptr += 16;
                {
                    size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                    if (new_blk > c.current_block_idx) {
                        publish_flag(c.flags_ptr, c.current_block_idx, 1);
                        c.current_block_idx = new_blk;
                    }
                }
                size_t i = 0;
                for (; i + 1 < arr->size(); i += 2) {
                    uint64_t val_a = (*arr)[i];
                    uint64_t val_b = (*arr)[i+1];
                    std::memcpy(c.ptr, &val_a, 8);
                    std::memcpy(c.ptr + 8, &val_b, 8);
                    c.ptr += 16;
                    {

                        size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;

                        if (new_blk > c.current_block_idx) {

                            publish_flag(c.flags_ptr, c.current_block_idx, 1);

                            c.current_block_idx = new_blk;

                        }

                    }
                }
                if (i < arr->size()) { 
                    uint64_t val_a = (*arr)[i];
                    std::memcpy(c.ptr, &val_a, 8);
                    c.ptr += 16;
                    {

                        size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;

                        if (new_blk > c.current_block_idx) {

                            publish_flag(c.flags_ptr, c.current_block_idx, 1);

                            c.current_block_idx = new_blk;

                        }

                    }
                }
                uint64_t end_h = 0; 
                uint32_t end_id = (entry.header & ~(1<<24)) | (1<<25);
                std::memcpy(&end_h, &end_id, 4);
                std::memcpy(c.ptr, &end_h, 8);
                c.ptr += 16;
                {
                    size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                    if (new_blk > c.current_block_idx) {
                        publish_flag(c.flags_ptr, c.current_block_idx, 1);
                        c.current_block_idx = new_blk;
                    }
                }
                break;
            }
            case FT_BOOL_PACKED: {
                const std::vector<bool>* arr = FIELD_ADDR(std::vector<bool>);
                uint64_t h = 0; 
                std::memcpy(&h, &entry.header, 4);
                uint32_t len = arr->size(); 
                std::memcpy((uint8_t*)&h + 4, &len, 4);
                std::memcpy(c.ptr, &h, 8);
                c.ptr += 16;
                {
                    size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                    if (new_blk > c.current_block_idx) {
                        publish_flag(c.flags_ptr, c.current_block_idx, 1);
                        c.current_block_idx = new_blk;
                    }
                }
                size_t i = 0;
                for (; i + 1 < arr->size(); i += 2) {
                    uint64_t val_a = 0; uint64_t val_b = 0;
                    bool tmp_a = (*arr)[i];
                    bool tmp_b = (*arr)[i+1];
                    std::memcpy(&val_a, &tmp_a, 1);
                    std::memcpy(&val_b, &tmp_b, 1);
                    std::memcpy(c.ptr, &val_a, 8);
                    std::memcpy(c.ptr + 8, &val_b, 8);
                    c.ptr += 16;
                    {

                        size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;

                        if (new_blk > c.current_block_idx) {

                            publish_flag(c.flags_ptr, c.current_block_idx, 1);

                            c.current_block_idx = new_blk;

                        }

                    }
                }
                if (i < arr->size()) { 
                    uint64_t val_a = 0;
                    bool tmp_a = (*arr)[i];
                    std::memcpy(&val_a, &tmp_a, 1);
                    std::memcpy(c.ptr, &val_a, 8);
                    c.ptr += 16;
                    {

                        size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;

                        if (new_blk > c.current_block_idx) {

                            publish_flag(c.flags_ptr, c.current_block_idx, 1);

                            c.current_block_idx = new_blk;

                        }

                    }
                }
                uint64_t end_h = 0; 
                uint32_t end_id = (entry.header & ~(1<<24)) | (1<<25);
                std::memcpy(&end_h, &end_id, 4);
                std::memcpy(c.ptr, &end_h, 8);
                c.ptr += 16;
                {
                    size_t new_blk = (c.ptr - c.base_ptr) >> BLK_SIZE_LOG;
                    if (new_blk > c.current_block_idx) {
                        publish_flag(c.flags_ptr, c.current_block_idx, 1);
                        c.current_block_idx = new_blk;
                    }
                }
                break;
            }
            case FT_REPEATED_SUBMSG:
                break;
        }
    }
}