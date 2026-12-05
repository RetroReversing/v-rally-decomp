#include "common.h"

extern s32 gPadFlags;
extern u8 gOrderState[];
extern u8 stream_state[];

/* Sets pad flag 0x4000, and when the stream header's word at +0x1E is zero,
 * marks order slot `slot` (0x44-byte entries at +0x2410) with flag 2. */
/* Sets the 0x4000 pad flag, and when the stream header's word at +0x1E is zero, marks order slot slotIndex (0x44-byte entries) with flag 2. */ void markOrderSlotIfStreamIdle(s32 slotIndex)
{
    s32 entryOffset;

    if (!(gPadFlags & 0x4000))
    {
        gPadFlags |= 0x4000;
    }
    if (*(u16 *)(*(u8 **)(stream_state + 0x32F2) + 0x1E) == 0)
    {
        entryOffset = (slotIndex & 0xFF) * 0x44;
        *(u16 *)(gOrderState + 0x2410 + entryOffset) |= 2;
    }
}
