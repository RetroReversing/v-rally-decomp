#include "common.h"

/* Folds this object's per-pass counters into its peak values (+4 and +6),
   clears the counters, rewrites the flag bits in +0x84 and resets the +0x14
   end pointer to the +0x10 start pointer. */
void objFoldCounters(char *obj)
{
    s32 entryCount;
    u16 passCount;
    s32 objFlags;

    entryCount = (*((s32 *)(obj + 0x14)) - *((s32 *)(obj + 0x10))) >> 3;
    if (*((u16 *)(obj + 4)) < entryCount) {
        *((u16 *)(obj + 4)) = entryCount;
    }
    passCount = *((u16 *)(obj + 0x7A));
    if (*((u16 *)(obj + 6)) < passCount) {
        *((u16 *)(obj + 6)) = passCount;
    }
    *((s32 *)(obj + 8)) = 0;
    *((u16 *)(obj + 0x7A)) = 0;
    *((u16 *)(obj + 0x78)) = 0;
    *((s32 *)(obj + 0x7C)) = 0;
    *((s32 *)(obj + 0x80)) = 0;
    *((s32 *)(obj + 0x18)) = 0;
    objFlags = *((s32 *)(obj + 0x84)) | 0x80000000;
    objFlags &= 0x87FFFFFF;
    objFlags |= 0x08000000;
    objFlags |= 0x04000000;
    objFlags &= 0xFCFFFFFF;
    objFlags &= 0xFF3FFFFF;
    objFlags |= 0x00400000;
    *((s32 *)(obj + 0x84)) = objFlags;
    *((s32 *)(obj + 0x14)) = *((s32 *)(obj + 0x10));
}
