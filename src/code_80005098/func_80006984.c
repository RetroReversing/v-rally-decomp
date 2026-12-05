#include "common.h"

/* Sets the three colour/flag bytes (+0xC, +0xD, +0xE) of entry entryIndex in the 16-byte entry table
 * that the object keeps at +0x70. The index is masked to 16 bits. */
void setEntryColorFlags(void *obj, s32 entryIndex, s8 colorR, s8 colorG, u8 flags) {
    s32 offset;

    offset = (entryIndex & 0xFFFF) * 0x10;
#ifdef PORT
    *(s8 *)(offset + *(s8 **)((s8 *)obj + 0x70) + 0xC) = colorR;
    *(s8 *)(offset + *(s8 **)((s8 *)obj + 0x70) + 0xD) = colorG;
    *(u8 *)(offset + *(s8 **)((s8 *)obj + 0x70) + 0xE) = flags;
#else
    *(s8 *)(offset + *(s32 *)((s8 *)obj + 0x70) + 0xC) = colorR;
    *(s8 *)(offset + *(s32 *)((s8 *)obj + 0x70) + 0xD) = colorG;
    *(u8 *)(offset + *(s32 *)((s8 *)obj + 0x70) + 0xE) = flags;
#endif
}
