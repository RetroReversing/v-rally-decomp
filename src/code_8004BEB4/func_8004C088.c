#include "common.h"

extern u8 gGfxQuadFrameCount;

/* Increments frame counter up to 2; once reached, sets bit 1 in object flags at offset 0xC. */
/* Counts gGfxQuadFrameCount up to 2; after that, sets bit 0x2 in the object's flags at +0xC unless bits 0x6 are already set. */ void gfxQuadTickAndFlag(s32 *quadObj) {
    s32 flags;

    if (gGfxQuadFrameCount >= 2) {
        flags = quadObj[3];
        if (!(flags & 6)) {
            quadObj[3] = flags | 2;
        }
    } else {
        gGfxQuadFrameCount++;
    }
}
