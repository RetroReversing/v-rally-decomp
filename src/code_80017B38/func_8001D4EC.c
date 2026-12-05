#include "common.h"

s32 strCmp(void *,void *); extern u8 gSpriteNameTable[],D_8009D474[]; extern u8 gOrderState[];
#define gSnapshotBlock (*(void **)(gOrderState+0x8A28))

/* Ors the sprite flag word of each named record in recList into the snapshot block's
 * word at +0xA0. Each 0x4C-byte record holds its name at +0x4C and its count at +0x44.
 * Each name is looked up in the 14-byte name table from the current record onward, and
 * the matching 16-bit flags from D_8009D474 are or-ed in. */
void snapshotApplySpriteFlags(u8 *recList)
{
    s32 nameIdx;
    u32 recIdx;
    s32 recOffset;
    u16 *flagPtr;
    u8 *nameBase;
    u8 *snapshot;
    s32 pad[2];

    if (gSnapshotBlock) {
        *(s32 *)((u8 *)gSnapshotBlock + 0xA0) = 0;
        recIdx = 0;
        if (*(u32 *)(recList + 0x44)) {
            nameBase = gSpriteNameTable;
            recOffset = 0x4C;
entryLoop:
            {
                nameIdx = 0;
#ifdef PORT
                while (strCmp(recList + recOffset, nameBase + (recIdx + nameIdx) * 14)) {
#else
                while (strCmp(recList + recOffset, (void *)((recIdx + nameIdx) * 14 + (u32)nameBase))) {
#endif
                    nameIdx++;
                }
                snapshot = gSnapshotBlock;
                flagPtr = (u16 *)(D_8009D474 + (recIdx + nameIdx) * 14);
                *(s32 *)(snapshot + 0xA0) |= *flagPtr;
                recIdx++;
                recOffset += 0x4C;
            }
            if (recIdx < *(u32 *)(recList + 0x44)) goto entryLoop;
        }
    }
}
