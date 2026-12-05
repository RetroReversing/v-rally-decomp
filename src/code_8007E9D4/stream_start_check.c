#include "common.h"

s32 stream_buffers_ready();
s32 taskSystemInit();
s32 streamStartEmptyHook();
s32 streamStartAlwaysReady();

/* Runs the stream prep step, then returns 1 only when the stream buffers are ready
 * and the second check passes. */
s32 stream_start_check(void) {
    s32 result;

    streamStartEmptyHook();
    result = 0;
    if (stream_buffers_ready() != 0) {
        result = 0;
        if (taskSystemInit() != 0) {
            result = streamStartAlwaysReady() != 0;
        }
    }
    return result;
}
