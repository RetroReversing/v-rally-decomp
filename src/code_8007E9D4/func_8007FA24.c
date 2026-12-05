#include "common.h"

s32 stream_buffer_init();
s32 memInitHeaps();
s32 stream_setup_links();
s32 stream_setup_links_b();
s32 installStreamHandlerTable();
s32 streamSetupBuffers();

/* Runs the stream buffer setup steps in order and returns the OR of their results; nonzero means
   a step failed. */
s32 stream_buffers_ready(void) {
    s32 status;

    status = stream_buffer_init();
    status = status | memInitHeaps();
    status = status | stream_setup_links();
    status = status | stream_setup_links_b();
    status = status | installStreamHandlerTable();
    return status | streamSetupBuffers();
}
