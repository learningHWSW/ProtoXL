#ifndef _SERIALIZE_H
#define _SERIALIZE_H

#include <ap_int.h>

const int NUM_PES = 8;

// AXI4 write burst length for the HBM interface
const int WRITE_BURSTLEN = 256;
const int WRITE_BUFFER_SIZE = 512;

// External field FIFO
const int EXT_FIFO_SIZE = 262144;
const int EXT_FIFO_BURSTLEN = 256;
const int EXT_FIFO_BURSTNUM = 1024;
const int EXT_FIFO_LEN_DEPTH = 1022;
const int LEFBL = 9;
const int LEFBN = 10;

// Block size and sync flag offset
const int BLK_SIZE_LOG = 14;
const int BLOCK_SIZE = 1 << BLK_SIZE_LOG;
const int FLAG_OFFSET = BLOCK_SIZE - 16;
// Internal field FIFO depth, in records. Defaults to BLOCK_SIZE as before; override with
// -DPROTOXL_INT_DEPTH=<entries> to study how much of the PIR spills to HBM.
#ifndef PROTOXL_INT_DEPTH
#define PROTOXL_INT_DEPTH BLOCK_SIZE
#endif
const int MAX_SUBBUF_SIZE = PROTOXL_INT_DEPTH;

// PIR input path: the host buffer is read as 512-bit beats, 4 x 16B fields per beat.
const int FIELDS_PER_BEAT = 4;
// Sync flags are byte-per-block, read 64 at a time in one 512-bit access so a ready run
// costs one PCIe round trip instead of one per block.
const int FLAGS_PER_WORD = 64;

const int SUBLEN = 32;
using sublen_type = ap_uint<SUBLEN>;

const int MAX_STACK_DEPTH = 15;
const int LEN_STREAM_COUNT = 14;

// Header bits 27..30: levels to pop after this slot. 0 = an END slot follows.
const int CLOSE_LEVELS_SHIFT = 27;
const int CLOSE_LEVELS_BITS  = 4;
const int MAX_CLOSE_LEVELS   = (1 << CLOSE_LEVELS_BITS) - 1;   // 15, field capacity
// Fold cap: the stack never holds more than this.
const int CLOSE_LEVELS_LIMIT = MAX_STACK_DEPTH - 1;            // 14
const unsigned int CLOSE_LEVELS_MASK = ((1u << CLOSE_LEVELS_BITS) - 1u) << CLOSE_LEVELS_SHIFT;

// Stream depths
// 16 entries so close_expander's injected END records do not backpressure pir_reader
const int REC_STREAM_DEPTH = 16;
const int PASS_STREAM_DEPTH = 8;
const int ENC_STREAM_DEPTH = 8;
const int LEN_STREAMS_DEPTH = 512;

// Stack process / flush switches (generated)
#define STACK_PROCESS_SWITCH(stack_ptr, nested_payload_size, len_streams) \
    switch(stack_ptr) { \
        case 1: len_streams[0].write(nested_payload_size); break; \
        case 2: len_streams[1].write(nested_payload_size); break; \
        case 3: len_streams[2].write(nested_payload_size); break; \
        case 4: len_streams[3].write(nested_payload_size); break; \
        case 5: len_streams[4].write(nested_payload_size); break; \
        case 6: len_streams[5].write(nested_payload_size); break; \
        case 7: len_streams[6].write(nested_payload_size); break; \
        case 8: len_streams[7].write(nested_payload_size); break; \
        case 9: len_streams[8].write(nested_payload_size); break; \
        case 10: len_streams[9].write(nested_payload_size); break; \
        case 11: len_streams[10].write(nested_payload_size); break; \
        case 12: len_streams[11].write(nested_payload_size); break; \
        case 13: len_streams[12].write(nested_payload_size); break; \
        case 14: len_streams[13].write(nested_payload_size); break; \
        default: break; \
    }

#define STACK_FLUSH_SWITCH(stack_ptr, real_len, len_streams) \
    switch(stack_ptr) { \
        case 1: real_len = len_streams[0].read(); break; \
        case 2: real_len = len_streams[1].read(); break; \
        case 3: real_len = len_streams[2].read(); break; \
        case 4: real_len = len_streams[3].read(); break; \
        case 5: real_len = len_streams[4].read(); break; \
        case 6: real_len = len_streams[5].read(); break; \
        case 7: real_len = len_streams[6].read(); break; \
        case 8: real_len = len_streams[7].read(); break; \
        case 9: real_len = len_streams[8].read(); break; \
        case 10: real_len = len_streams[9].read(); break; \
        case 11: real_len = len_streams[10].read(); break; \
        case 12: real_len = len_streams[11].read(); break; \
        case 13: real_len = len_streams[12].read(); break; \
        case 14: real_len = len_streams[13].read(); break; \
        default: real_len = 0; break; \
    }

// Non-blocking variants, used when ABL_READ_REV feeds records to the decoder in
// reverse order. Reversed input breaks the start/end pairing the stack relies
// on, so a level can be flushed that was never processed (and vice versa). The
// blocking macros would wait forever on such a stream and DEADLOCK the dataflow
// in hardware, which cannot be timed at all. These substitute 0 on an empty
// stream and drop on a full one, so the kernel always terminates. The lengths
// it emits are meaningless in that mode - expected, since reverse input is not
// functionally verified.
#define STACK_PROCESS_SWITCH_NB(stack_ptr, nested_payload_size, len_streams) \
    switch(stack_ptr) { \
        case 1: if(!len_streams[0].full()) len_streams[0].write(nested_payload_size); break; \
        case 2: if(!len_streams[1].full()) len_streams[1].write(nested_payload_size); break; \
        case 3: if(!len_streams[2].full()) len_streams[2].write(nested_payload_size); break; \
        case 4: if(!len_streams[3].full()) len_streams[3].write(nested_payload_size); break; \
        case 5: if(!len_streams[4].full()) len_streams[4].write(nested_payload_size); break; \
        case 6: if(!len_streams[5].full()) len_streams[5].write(nested_payload_size); break; \
        case 7: if(!len_streams[6].full()) len_streams[6].write(nested_payload_size); break; \
        case 8: if(!len_streams[7].full()) len_streams[7].write(nested_payload_size); break; \
        case 9: if(!len_streams[8].full()) len_streams[8].write(nested_payload_size); break; \
        case 10: if(!len_streams[9].full()) len_streams[9].write(nested_payload_size); break; \
        case 11: if(!len_streams[10].full()) len_streams[10].write(nested_payload_size); break; \
        case 12: if(!len_streams[11].full()) len_streams[11].write(nested_payload_size); break; \
        case 13: if(!len_streams[12].full()) len_streams[12].write(nested_payload_size); break; \
        case 14: if(!len_streams[13].full()) len_streams[13].write(nested_payload_size); break; \
        default: break; \
    }

#define STACK_FLUSH_SWITCH_NB(stack_ptr, real_len, len_streams) \
    switch(stack_ptr) { \
        case 1: real_len = len_streams[0].empty() ? (sublen_type)0 : len_streams[0].read(); break; \
        case 2: real_len = len_streams[1].empty() ? (sublen_type)0 : len_streams[1].read(); break; \
        case 3: real_len = len_streams[2].empty() ? (sublen_type)0 : len_streams[2].read(); break; \
        case 4: real_len = len_streams[3].empty() ? (sublen_type)0 : len_streams[3].read(); break; \
        case 5: real_len = len_streams[4].empty() ? (sublen_type)0 : len_streams[4].read(); break; \
        case 6: real_len = len_streams[5].empty() ? (sublen_type)0 : len_streams[5].read(); break; \
        case 7: real_len = len_streams[6].empty() ? (sublen_type)0 : len_streams[6].read(); break; \
        case 8: real_len = len_streams[7].empty() ? (sublen_type)0 : len_streams[7].read(); break; \
        case 9: real_len = len_streams[8].empty() ? (sublen_type)0 : len_streams[8].read(); break; \
        case 10: real_len = len_streams[9].empty() ? (sublen_type)0 : len_streams[9].read(); break; \
        case 11: real_len = len_streams[10].empty() ? (sublen_type)0 : len_streams[10].read(); break; \
        case 12: real_len = len_streams[11].empty() ? (sublen_type)0 : len_streams[11].read(); break; \
        case 13: real_len = len_streams[12].empty() ? (sublen_type)0 : len_streams[12].read(); break; \
        case 14: real_len = len_streams[13].empty() ? (sublen_type)0 : len_streams[13].read(); break; \
        default: real_len = 0; break; \
    }

#endif
