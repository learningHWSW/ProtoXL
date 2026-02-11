
#pragma once
#include <cstdint>
#include <vector>
#include <cstring>
#include <string>
#include <iostream>
#include <cstdlib>
#include <algorithm>

#if defined(__GNUC__) || defined(__clang__)
    #define LIKELY(x)   __builtin_expect(!!(x), 1)
    #define UNLIKELY(x) __builtin_expect(!!(x), 0)
    #define FORCE_INLINE __attribute__((always_inline)) inline
#else
    #define LIKELY(x)   (x)
    #define UNLIKELY(x) (x)
    #define FORCE_INLINE inline
#endif

struct DynBuf {
    uint8_t* data;
    size_t capacity;
    size_t offset;       // Allocation Cursor (used in Layout)
    size_t fill_offset;  // Write Cursor (used in Fill)
    size_t growth_factor;

    DynBuf(size_t gf, size_t init_cap) : capacity(init_cap), offset(0), fill_offset(0), growth_factor(gf) {
        data = (uint8_t*)std::malloc(capacity);
        if (!data) exit(1);
    }
    ~DynBuf() { if(data) std::free(data); }

    void grow(size_t required_size) {
        size_t new_cap = capacity ? capacity : 1024;
        while (new_cap < required_size) {
            new_cap *= growth_factor;
            if (new_cap < capacity) { new_cap = required_size; break; }
        }
        uint8_t* new_data = (uint8_t*)std::realloc(data, new_cap);
        if (!new_data) exit(1);
        data = new_data;
        capacity = new_cap;
    }

    // --- Layout Phase: Allocate and Advance ---
    FORCE_INLINE uint8_t* alloc_layout(size_t size) {
        if (UNLIKELY(offset + size > capacity)) grow(offset + size);
        uint8_t* ptr = data + offset;
        offset += size;
        return ptr;
    }

    // --- Fill Phase: Just Advance ---
    FORCE_INLINE uint8_t* get_fill_ptr(size_t size) {
        // No bounds check needed if Layout was correct
        uint8_t* ptr = data + fill_offset;
        fill_offset += size;
        return ptr;
    }
};

class FPGA_Friendly_M1 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M1(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M1(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M1() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M2 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M2(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M2(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M2() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M3 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M3(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M3(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M3() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M4 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M4(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M4(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M4() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M5 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M5(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M5(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M5() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M6 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M6(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M6(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M6() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M7 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M7(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M7(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M7() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M8 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M8(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M8(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M8() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M9 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M9(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M9(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M9() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M10 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M10(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M10(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M10() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M11 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M11(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M11(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M11() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M12 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M12(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M12(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M12() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M13 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M13(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M13(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M13() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M14 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M14(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M14(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M14() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M15 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M15(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M15(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M15() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M16 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M16(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M16(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M16() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M17 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M17(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M17(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M17() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M18 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M18(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M18(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M18() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M19 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M19(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M19(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M19() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M20 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M20(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M20(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M20() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M21 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M21(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M21(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M21() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M22 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M22(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M22(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M22() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M23 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M23(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M23(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M23() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M24 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M24(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M24(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M24() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M25 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M25(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M25(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M25() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M26 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M26(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M26(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M26() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M27 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M27(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M27(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M27() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M28 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M28(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M28(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M28() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M29 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M29(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M29(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M29() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M30 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M30(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M30(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M30() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M31 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M31(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M31(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M31() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};
class FPGA_Friendly_M32 {
public:
    static constexpr size_t INITIAL_ALLOC_SIZE = 201024;
    static constexpr uint32_t header_for_fromnodeid = 257U;
    static constexpr uint32_t header_for_tonodeid = 513U;
    DynBuf* buf = nullptr; bool is_owner = false;
    explicit FPGA_Friendly_M32(size_t gf = 2) { buf = new DynBuf(gf, INITIAL_ALLOC_SIZE); is_owner = true; }
    explicit FPGA_Friendly_M32(DynBuf* shared_buf, int dummy = 0) { buf = shared_buf; is_owner = false; (void)dummy; }
    ~FPGA_Friendly_M32() { if (is_owner && buf) delete buf; }
    DynBuf* get_curr_ptr() { return buf; }
    void reset_cursor() { if(buf) buf->fill_offset = 0; }
    const uint8_t* data() const { return buf->data; }
    size_t size() const { return buf->offset; }

    void layout_fromnodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_fromnodeid, 4);
         }
    }
    void fill_fromnodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
    void layout_tonodeid(size_t count) {
         if(count == 0) return;
         uint8_t* p = buf->alloc_layout(count * 16);
         for(size_t i=0; i<count; ++i) {
             memset(p + (i*16), 0, 16);
             memcpy(p + (i*16), &header_for_tonodeid, 4);
         }
    }
    void fill_tonodeid(const std::vector<uint32_t>& vals) {
        size_t count = vals.size(); if(count == 0) return;
        uint8_t* p = buf->get_fill_ptr(count * 16);
        for(size_t i=0; i<count; ++i) {
            memcpy(p + (i*16) + 8, &vals[i], 4);
        }
    }
};

// --------------------------------------------------------
// Auto-generated Setters (Appended)
// --------------------------------------------------------
#include "benchmark_data.h"

void run_layout_M1(FPGA_Friendly_M1& wrapper, const RawData_M1& raw);
void run_fill_M1(FPGA_Friendly_M1& wrapper, const RawData_M1& raw);
void run_layout_M2(FPGA_Friendly_M2& wrapper, const RawData_M2& raw);
void run_fill_M2(FPGA_Friendly_M2& wrapper, const RawData_M2& raw);
void run_layout_M3(FPGA_Friendly_M3& wrapper, const RawData_M3& raw);
void run_fill_M3(FPGA_Friendly_M3& wrapper, const RawData_M3& raw);
void run_layout_M4(FPGA_Friendly_M4& wrapper, const RawData_M4& raw);
void run_fill_M4(FPGA_Friendly_M4& wrapper, const RawData_M4& raw);
void run_layout_M5(FPGA_Friendly_M5& wrapper, const RawData_M5& raw);
void run_fill_M5(FPGA_Friendly_M5& wrapper, const RawData_M5& raw);
void run_layout_M6(FPGA_Friendly_M6& wrapper, const RawData_M6& raw);
void run_fill_M6(FPGA_Friendly_M6& wrapper, const RawData_M6& raw);
void run_layout_M7(FPGA_Friendly_M7& wrapper, const RawData_M7& raw);
void run_fill_M7(FPGA_Friendly_M7& wrapper, const RawData_M7& raw);
void run_layout_M8(FPGA_Friendly_M8& wrapper, const RawData_M8& raw);
void run_fill_M8(FPGA_Friendly_M8& wrapper, const RawData_M8& raw);
void run_layout_M9(FPGA_Friendly_M9& wrapper, const RawData_M9& raw);
void run_fill_M9(FPGA_Friendly_M9& wrapper, const RawData_M9& raw);
void run_layout_M10(FPGA_Friendly_M10& wrapper, const RawData_M10& raw);
void run_fill_M10(FPGA_Friendly_M10& wrapper, const RawData_M10& raw);
void run_layout_M11(FPGA_Friendly_M11& wrapper, const RawData_M11& raw);
void run_fill_M11(FPGA_Friendly_M11& wrapper, const RawData_M11& raw);
void run_layout_M12(FPGA_Friendly_M12& wrapper, const RawData_M12& raw);
void run_fill_M12(FPGA_Friendly_M12& wrapper, const RawData_M12& raw);
void run_layout_M13(FPGA_Friendly_M13& wrapper, const RawData_M13& raw);
void run_fill_M13(FPGA_Friendly_M13& wrapper, const RawData_M13& raw);
void run_layout_M14(FPGA_Friendly_M14& wrapper, const RawData_M14& raw);
void run_fill_M14(FPGA_Friendly_M14& wrapper, const RawData_M14& raw);
void run_layout_M15(FPGA_Friendly_M15& wrapper, const RawData_M15& raw);
void run_fill_M15(FPGA_Friendly_M15& wrapper, const RawData_M15& raw);
void run_layout_M16(FPGA_Friendly_M16& wrapper, const RawData_M16& raw);
void run_fill_M16(FPGA_Friendly_M16& wrapper, const RawData_M16& raw);
void run_layout_M17(FPGA_Friendly_M17& wrapper, const RawData_M17& raw);
void run_fill_M17(FPGA_Friendly_M17& wrapper, const RawData_M17& raw);
void run_layout_M18(FPGA_Friendly_M18& wrapper, const RawData_M18& raw);
void run_fill_M18(FPGA_Friendly_M18& wrapper, const RawData_M18& raw);
void run_layout_M19(FPGA_Friendly_M19& wrapper, const RawData_M19& raw);
void run_fill_M19(FPGA_Friendly_M19& wrapper, const RawData_M19& raw);
void run_layout_M20(FPGA_Friendly_M20& wrapper, const RawData_M20& raw);
void run_fill_M20(FPGA_Friendly_M20& wrapper, const RawData_M20& raw);
void run_layout_M21(FPGA_Friendly_M21& wrapper, const RawData_M21& raw);
void run_fill_M21(FPGA_Friendly_M21& wrapper, const RawData_M21& raw);
void run_layout_M22(FPGA_Friendly_M22& wrapper, const RawData_M22& raw);
void run_fill_M22(FPGA_Friendly_M22& wrapper, const RawData_M22& raw);
void run_layout_M23(FPGA_Friendly_M23& wrapper, const RawData_M23& raw);
void run_fill_M23(FPGA_Friendly_M23& wrapper, const RawData_M23& raw);
void run_layout_M24(FPGA_Friendly_M24& wrapper, const RawData_M24& raw);
void run_fill_M24(FPGA_Friendly_M24& wrapper, const RawData_M24& raw);
void run_layout_M25(FPGA_Friendly_M25& wrapper, const RawData_M25& raw);
void run_fill_M25(FPGA_Friendly_M25& wrapper, const RawData_M25& raw);
void run_layout_M26(FPGA_Friendly_M26& wrapper, const RawData_M26& raw);
void run_fill_M26(FPGA_Friendly_M26& wrapper, const RawData_M26& raw);
void run_layout_M27(FPGA_Friendly_M27& wrapper, const RawData_M27& raw);
void run_fill_M27(FPGA_Friendly_M27& wrapper, const RawData_M27& raw);
void run_layout_M28(FPGA_Friendly_M28& wrapper, const RawData_M28& raw);
void run_fill_M28(FPGA_Friendly_M28& wrapper, const RawData_M28& raw);
void run_layout_M29(FPGA_Friendly_M29& wrapper, const RawData_M29& raw);
void run_fill_M29(FPGA_Friendly_M29& wrapper, const RawData_M29& raw);
void run_layout_M30(FPGA_Friendly_M30& wrapper, const RawData_M30& raw);
void run_fill_M30(FPGA_Friendly_M30& wrapper, const RawData_M30& raw);
void run_layout_M31(FPGA_Friendly_M31& wrapper, const RawData_M31& raw);
void run_fill_M31(FPGA_Friendly_M31& wrapper, const RawData_M31& raw);
void run_layout_M32(FPGA_Friendly_M32& wrapper, const RawData_M32& raw);
void run_fill_M32(FPGA_Friendly_M32& wrapper, const RawData_M32& raw);

inline void run_layout_M1(FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M2(FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M3(FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M4(FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M5(FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M6(FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M7(FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M8(FPGA_Friendly_M8& wrapper, const RawData_M8& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M9(FPGA_Friendly_M9& wrapper, const RawData_M9& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M10(FPGA_Friendly_M10& wrapper, const RawData_M10& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M11(FPGA_Friendly_M11& wrapper, const RawData_M11& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M12(FPGA_Friendly_M12& wrapper, const RawData_M12& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M13(FPGA_Friendly_M13& wrapper, const RawData_M13& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M14(FPGA_Friendly_M14& wrapper, const RawData_M14& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M15(FPGA_Friendly_M15& wrapper, const RawData_M15& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M16(FPGA_Friendly_M16& wrapper, const RawData_M16& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M17(FPGA_Friendly_M17& wrapper, const RawData_M17& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M18(FPGA_Friendly_M18& wrapper, const RawData_M18& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M19(FPGA_Friendly_M19& wrapper, const RawData_M19& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M20(FPGA_Friendly_M20& wrapper, const RawData_M20& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M21(FPGA_Friendly_M21& wrapper, const RawData_M21& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M22(FPGA_Friendly_M22& wrapper, const RawData_M22& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M23(FPGA_Friendly_M23& wrapper, const RawData_M23& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M24(FPGA_Friendly_M24& wrapper, const RawData_M24& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M25(FPGA_Friendly_M25& wrapper, const RawData_M25& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M26(FPGA_Friendly_M26& wrapper, const RawData_M26& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M27(FPGA_Friendly_M27& wrapper, const RawData_M27& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M28(FPGA_Friendly_M28& wrapper, const RawData_M28& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M29(FPGA_Friendly_M29& wrapper, const RawData_M29& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M30(FPGA_Friendly_M30& wrapper, const RawData_M30& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M31(FPGA_Friendly_M31& wrapper, const RawData_M31& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_layout_M32(FPGA_Friendly_M32& wrapper, const RawData_M32& raw) {
    wrapper.layout_fromnodeid(raw.fromnodeid.size());
    wrapper.layout_tonodeid(raw.tonodeid.size());
}

inline void run_fill_M1(FPGA_Friendly_M1& wrapper, const RawData_M1& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M2(FPGA_Friendly_M2& wrapper, const RawData_M2& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M3(FPGA_Friendly_M3& wrapper, const RawData_M3& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M4(FPGA_Friendly_M4& wrapper, const RawData_M4& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M5(FPGA_Friendly_M5& wrapper, const RawData_M5& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M6(FPGA_Friendly_M6& wrapper, const RawData_M6& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M7(FPGA_Friendly_M7& wrapper, const RawData_M7& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M8(FPGA_Friendly_M8& wrapper, const RawData_M8& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M9(FPGA_Friendly_M9& wrapper, const RawData_M9& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M10(FPGA_Friendly_M10& wrapper, const RawData_M10& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M11(FPGA_Friendly_M11& wrapper, const RawData_M11& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M12(FPGA_Friendly_M12& wrapper, const RawData_M12& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M13(FPGA_Friendly_M13& wrapper, const RawData_M13& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M14(FPGA_Friendly_M14& wrapper, const RawData_M14& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M15(FPGA_Friendly_M15& wrapper, const RawData_M15& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M16(FPGA_Friendly_M16& wrapper, const RawData_M16& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M17(FPGA_Friendly_M17& wrapper, const RawData_M17& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M18(FPGA_Friendly_M18& wrapper, const RawData_M18& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M19(FPGA_Friendly_M19& wrapper, const RawData_M19& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M20(FPGA_Friendly_M20& wrapper, const RawData_M20& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M21(FPGA_Friendly_M21& wrapper, const RawData_M21& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M22(FPGA_Friendly_M22& wrapper, const RawData_M22& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M23(FPGA_Friendly_M23& wrapper, const RawData_M23& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M24(FPGA_Friendly_M24& wrapper, const RawData_M24& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M25(FPGA_Friendly_M25& wrapper, const RawData_M25& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M26(FPGA_Friendly_M26& wrapper, const RawData_M26& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M27(FPGA_Friendly_M27& wrapper, const RawData_M27& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M28(FPGA_Friendly_M28& wrapper, const RawData_M28& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M29(FPGA_Friendly_M29& wrapper, const RawData_M29& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M30(FPGA_Friendly_M30& wrapper, const RawData_M30& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M31(FPGA_Friendly_M31& wrapper, const RawData_M31& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

inline void run_fill_M32(FPGA_Friendly_M32& wrapper, const RawData_M32& raw) {
    wrapper.fill_fromnodeid(raw.fromnodeid);
    wrapper.fill_tonodeid(raw.tonodeid);
}

