#include "common.h"

extern char sHudSlotTileIndex[];

/* Bumps the per-slot tile counter sHudSlotTileIndex[slot] by one, saturating at 8. Returns 0. */
s32 hudBumpSlotTile(s32 unused, s32 slot) {
    u8 count;

    count = *(sHudSlotTileIndex + slot);
    if (count < 8U) {
        *(sHudSlotTileIndex + slot) = count + 1;
    }
    return 0;
}
