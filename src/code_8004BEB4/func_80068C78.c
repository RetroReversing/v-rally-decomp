#include "common.h"

extern u8 sHudSlotTileIndex[];

/* Decrements the byte counter sHudSlotTileIndex[index] unless it is already zero. Returns 0. */
/* Decrements the HUD tile counter for a slot, stopping at zero. Returns 0. */ s32 hudDecSlotTileCount(s32 unusedArg, s32 slot) {
    u8 count;

    count = *(sHudSlotTileIndex + slot);
    if (count != 0) {
        *(sHudSlotTileIndex + slot) = count - 1;
    }
    return 0;
}
