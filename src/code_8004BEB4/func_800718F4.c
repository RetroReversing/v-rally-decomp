#include "common.h"

s32 selectSetActiveSub();
extern char stream_state[];

/* Steps the select-screen counter at +0x22 of the active select state down by one. When it is
 * zero, it restarts from the entry count at +0x14 of the entry selected by the group at +0x1E
 * and the index at +0x20 (0x2C4-byte entries). Then selects the new counter value and returns 0. */
s32 selectStepCounter(s32 panel)
{
    char *sel;
    s32 count;

    sel = *((char **)(stream_state + 0x32F2));
    if (*((u16 *)(sel + 0x22)) == 0) {
        count = *((u16 *)(*((char **)(stream_state + 0x10386 + *((u16 *)(sel + 0x1E)) * 4)) + *((u16 *)(sel + 0x20)) * 0x2C4 + 0x14));
    } else {
        count = *((u16 *)(sel + 0x22));
    }
    *((u16 *)(sel + 0x22)) = count - 1;
    selectSetActiveSub(panel, *((u16 *)(*((char **)(stream_state + 0x32F2)) + 0x22)));
    return 0;
}
