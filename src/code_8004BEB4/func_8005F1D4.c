#include "common.h"

extern unsigned short D_800C3556;
s32 slotSetSelected();

/* Toggles bit 0 of the 16-bit select flag D_800C3556, then passes slot and the new low bit of that flag to slotSetSelected. Always returns 0. */
s32 selectToggleFlag0001(s32 slot)
{
    u16 *flags;
    u16 value;
    u16 cur;

    flags = &D_800C3556;
    cur = *flags;
    value = cur & 1;
    if (!(value == 0)) {
        value = cur & 0xFFFE;
    } else {
        value = cur | 1;
    }
    *flags = value;
    slotSetSelected(slot, D_800C3556 & 1);
    return 0;
}
