#include "common.h"

/* Points stream_state's slot at sStreamHandlerTable and copies the word at 0x7032 into 0x703A; always returns 1. */
extern s32 sStreamHandlerTable;
extern s32 stream_state;

/* Installs the stream handler table pointer and copies the buffer word at 0x7032 into 0x703A; always returns 1. */ s32 installStreamHandlerTable(void) {
    *(s32 **)((s8 *)&stream_state + 0x5912) = &sStreamHandlerTable;
    *(s32 *)((s8 *)&stream_state + 0x703A) = *(s32 *)((s8 *)&stream_state + 0x7032);
    return 1;
}
