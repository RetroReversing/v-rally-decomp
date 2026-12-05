#include "common.h"

extern u8 *gControllerInputContext;
s8 input_get_stick_axis(s32 slot, s32 mode);

/* Picks the gain mode for a slot by matching flags against the slot's two mask words (+0x68
 * selects mode 0x20000, +0x6C selects mode 0x10000). Returns 0 when neither matches, otherwise
 * the gain from input_get_stick_axis. */
s8 inputStickGainForSlot(s32 slot, s32 flags)
{
    s32 idx;
    u8 *base;
    u8 *entry;
    s32 mode;

    base = gControllerInputContext;
    idx = slot & 0xFF;
    entry = base + idx * 0x14;
    if (flags == *(s32 *)(entry + 0x68)) {
        mode = 0x20000;
    } else if (flags == *(s32 *)(entry + 0x6C)) {
        mode = 0x10000;
    } else {
        return 0;
    }
    return input_get_stick_axis(idx, mode);
}
