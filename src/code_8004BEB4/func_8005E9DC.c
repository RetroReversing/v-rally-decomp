#include "common.h"

s32 select_copy_entry_label();
extern void *gSelectState;
extern void hudRefreshFrame();
extern void pushStreamFloatParams();
extern void stream_free_all();

/* Copies the select screen's entry label, then stores the three select-screen callbacks in gSelectState (at +0x288, +0x28C, +0x290). Returns 0. */
s32 selectSetCallbacks(void) {
    select_copy_entry_label();
    *(void **)((char *)gSelectState + 0x288) = &hudRefreshFrame;
    *(void **)((char *)gSelectState + 0x28C) = &pushStreamFloatParams;
    *(void **)((char *)gSelectState + 0x290) = &stream_free_all;
    return 0;
}
