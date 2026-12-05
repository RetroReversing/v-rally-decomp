#include "common.h"

extern char *gSelectState;
extern char stream_state[];
s32 slotSetSelected();

/* Steps the toggle byte (+9) of the current select entry: 0 counts up, anything else counts down,
 * then passes the new value to slotSetSelected. Always returns 1. */
/* Steps the toggle byte (+9) of the current select entry: 0 counts up, anything else counts down, then passes the new value to slotSetSelected. */ s32 cycleSelectToggle(s32 slot)
{
    char *selectBase;
    char *selectEntry;
    u8 entryIndex;

    selectBase = *(char **)(stream_state + 0x32F2);
    entryIndex = *(u8 *)(selectBase + *(s8 *)(gSelectState + 0x228) + 0x32);
    selectEntry = selectBase + (entryIndex * 40 + 0x44);
    if (*(u8 *)(selectEntry + 9) == 0) {
        *(u8 *)(selectEntry + 9) = *(u8 *)(selectEntry + 9) + 1;
    } else {
        *(u8 *)(selectEntry + 9) = *(u8 *)(selectEntry + 9) - 1;
    }
    slotSetSelected(slot, *(u8 *)(selectEntry + 9));
    return 1;
}
