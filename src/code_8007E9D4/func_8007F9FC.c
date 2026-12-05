#include "common.h"

/* Stream buffer setup step: points the stream state at the buffer table streamHeapHandlerTable and copies
 * the word at +0x7032 into +0x7042. Returns 1 (always succeeds). */
extern s32 streamHeapHandlerTable;
extern s32 stream_state;

/* Points the stream state at the heap handler table and copies the word at +0x7032 into +0x7042; always returns 1. */ s32 streamSetupBuffers(void) {
    *(s32 **)((u8 *)&stream_state + 0x591A) = &streamHeapHandlerTable;
    *(s32 *)((u8 *)&stream_state + 0x7042) = *(s32 *)((u8 *)&stream_state + 0x7032);
    return 1;
}
