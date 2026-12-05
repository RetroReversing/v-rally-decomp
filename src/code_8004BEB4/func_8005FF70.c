#include "common.h"

s32 slotSetSelected();
extern char stream_state[];

/* Picks the next selection step for the current select entry: sets flag 0x1000
 * (step 1), then 0x2000 (step 2), then 0x4000 (step 3), whichever is still
 * clear, and reports the step to slot 0x1B. Always returns 0. */
/* Advances the selection step of the current select entry: sets the first clear flag among 0x1000, 0x2000, 0x4000 and reports the step to slot 0x1B. */ s32 advanceSelectStep(void)
{
    s32 step;
    u16 entryFlags;

    entryFlags = *((u16 *) (((char *) *(void **) (stream_state + 0x32F2)) + 0x2A));
    if (!(entryFlags & 0x1000)) {
        *((u16 *) (((char *) *(void **) (stream_state + 0x32F2)) + 0x2A)) = (u16) (entryFlags | 0x1000);
        step = 1;
    } else if (!(entryFlags & 0x2000)) {
        *((u16 *) (((char *) *(void **) (stream_state + 0x32F2)) + 0x2A)) = (u16) (entryFlags | 0x2000);
        step = 2;
    } else {
        step = 3;
        if (!(entryFlags & 0x4000)) {
            *((u16 *) (((char *) *(void **) (stream_state + 0x32F2)) + 0x2A)) = (u16) (entryFlags | 0x4000);
        }
    }
    slotSetSelected(0x1B, step);
    return 0;
}
