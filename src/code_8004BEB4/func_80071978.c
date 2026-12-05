#include "common.h"

s32 selectSetActiveSub();
extern char stream_state[];

/* Steps the current stream's cursor (+0x22) to the next entry of its track list, wrapping to 0
 * after the last one, then tells the select code the new cursor. Always returns 0. */
s32 selectAdvanceStreamCursor(s32 slot)
{
    if (*((u16 *)(*((char **)(stream_state + 0x32F2)) + 0x22)) >= *((u16 *)(*((char **)(stream_state + 0x10386 + *((u16 *)(*((char **)(stream_state + 0x32F2)) + 0x1E)) * 4)) + *((u16 *)(*((char **)(stream_state + 0x32F2)) + 0x20)) * 0x2C4 + 0x14)) - 1)
    {
        *((u16 *)(*((char **)(stream_state + 0x32F2)) + 0x22)) = 0;
    }
    else
    {
        *((u16 *)(*((char **)(stream_state + 0x32F2)) + 0x22)) = *((u16 *)(*((char **)(stream_state + 0x32F2)) + 0x22)) + 1;
    }

    selectSetActiveSub(slot, *((u16 *)(*((char **)(stream_state + 0x32F2)) + 0x22)));
    return 0;
}
