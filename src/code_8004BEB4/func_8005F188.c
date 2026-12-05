#include "common.h"

s32 slotSetSelected(s32, s32);
extern char stream_state[];

/* Toggles bit 0 (selected) of the record at stream_state+0x32F2 (flags are at offset 9), then
   reports the new state to slot arg0. Returns 0. */
/* Toggles bit 0 (selected) of the record at stream_state+0x32F2 (flags are at word offset 9), then reports the new state to slot. Returns 0. */ s32 toggleSelectFlagAndNotify(s32 slot)
{
    u16 *selRecord;
    u16 recFlags;

    selRecord = *(u16 **)(stream_state + 0x32F2);
    recFlags = selRecord[9];
    selRecord[9] = (recFlags & 1) ? (recFlags & 0xFFFE) : (recFlags | 1);
    slotSetSelected(slot, (*(u16 **)(stream_state + 0x32F2))[9] & 1);
    return 0;
}
