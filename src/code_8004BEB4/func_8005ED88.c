#include "common.h"

s32 selectDrawSlot(s32 id, s16 value, s32 flags);
extern char stream_state[];

/* Sends three stream float parameters to the mixer slots 0xC, 0xD and 0xE. Each float is scaled by 8 and
 * truncated to s16 before the call. */
void pushStreamFloatParams(void) {
    selectDrawSlot(0xC, (s16) (s32) (*(f32 *) (stream_state + 0x3332) * 8.0f), 0);
    selectDrawSlot(0xD, (s16) (s32) (*(f32 *) (stream_state + 0x333A) * 8.0f), 0);
    selectDrawSlot(0xE, (s16) (s32) (*(f32 *) (stream_state + 0x332E) * 8.0f), 0);
}
