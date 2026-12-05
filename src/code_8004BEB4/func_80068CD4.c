#include "common.h"

extern u32 gNibbleBitTable[];
extern u8 sHudSlotTileIndex[16];
#define D_800A1684 (sHudSlotTileIndex + 8)

/* Cache update for entry arg1: looks for one of the 8 slots in D_800A1684 whose key
 * (gNibbleBitTable indexed through the slot) equals the key of entry arg1. If found, that
 * slot takes over entry arg1's values in both tables. Then entry arg1 is refreshed
 * from the first table. Always returns 0. */
/* Finds a HUD slot whose cached key matches entry's key; if one exists, it takes over the entry's values, then refreshes the entry from the slot table. */ s32 hudSlotCacheUpdate(s32 unused, s32 entry)
{
    u8 matchSlot;
    u32 entryKey;

    entryKey = gNibbleBitTable[sHudSlotTileIndex[entry]];
    for (matchSlot = 0; matchSlot < 8; matchSlot++) {
        if (gNibbleBitTable[D_800A1684[matchSlot]] == entryKey) {
            break;
        }
    }
    if (matchSlot != 8) {
        sHudSlotTileIndex[matchSlot] = D_800A1684[entry];
        D_800A1684[matchSlot] = D_800A1684[entry];
    }
    D_800A1684[entry] = sHudSlotTileIndex[entry];
    return 0;
}
