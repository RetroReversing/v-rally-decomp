#include "common.h"

extern char stream_state[];
s32 slotSetSelected(s32, s32);

/* Toggles bit 0x100 in the flags (+0x2C) of the object at stream_state+0x32F2, then
 * reports the new state (1 when the bit was set) to slot 0x1A. */
/* Toggles bit 0x100 in the flags (+0x2C) of the object at stream_state+0x32F2, then reports the new state (1 when the bit was set) to slot 0x1A. */ s32 toggleSelectedObjFlag(void) {
    s32 isSet;
    u16 objFlags;

    objFlags = *(u16 *)(*(char **)(stream_state + 0x32F2) + 0x2C);
    isSet = 0;
    if (objFlags & 0x100) {
        *(u16 *)(*(char **)(stream_state + 0x32F2) + 0x2C) = (u16)(objFlags & 0xFEFF);
    } else {
        *(u16 *)(*(char **)(stream_state + 0x32F2) + 0x2C) = (u16)(objFlags | 0x100);
        isSet = 1;
    }
    slotSetSelected(0x1A, isSet);
    return 0;
}
