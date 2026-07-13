#ifndef _SERIALIZE_H
#define _SERIALIZE_H

#include <ap_int.h>

const int NUM_PES = 16;

/* 
 * AXI4 Write Burst Length for the global memory interface. 
 * Tuned for HBM bandwidth efficiency on the target platform (e.g., U55C).
 */
const int WRITE_BURSTLEN = 256;
const int WRITE_BUFFER_SIZE = 512;

/*
 * Depth of the external field FIFO. Sized to safely absorb the bursty 
 * generation of variable-length fields before they are written to HBM.
 */
const int EXT_FIFO_SIZE = 262144;
const int EXT_FIFO_BURSTLEN = 256;
const int EXT_FIFO_BURSTNUM = 1024;
const int EXT_FIFO_LEN_DEPTH = 1022;
const int LEFBL = 9;
const int LEFBN = 10;

/* 
 * Block size configuration. 
 * Defines the sub-buffer granularity (MAX_SUBBUF_SIZE) and the boundary 
 * offset where synchronization flags (FLAG_OFFSET) are injected into the 
 * data stream for host-side polling.
 */
const int BLK_SIZE_LOG = 14;
const int BLOCK_SIZE = 1 << BLK_SIZE_LOG;
const int FLAG_OFFSET = BLOCK_SIZE - 16;
const int MAX_SUBBUF_SIZE = BLOCK_SIZE;

/*
 * Global constants and stream depths.
 */
const int SUBLEN = 32;
using sublen_type = ap_uint<SUBLEN>;

const int MAX_STACK_DEPTH = 15;
const int LEN_STREAM_COUNT = 14;

// Stream Depths
const int REC_STREAM_DEPTH = 2;
const int PASS_STREAM_DEPTH = 8;
const int ENC_STREAM_DEPTH = 8;
const int LEN_STREAMS_DEPTH = 512;

/*
 * Auto-generated switch statements for Stack Process and Flush
 */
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

#endif
