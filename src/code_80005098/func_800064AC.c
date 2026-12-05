#include "common.h"

s32 dlReserveVertices(void *, s32);

/* Appends one flat-shaded triangle to the display list in gfx (the first call
 * also emits the state setup words). Returns the index of the first vertex used. */
s32 appendFlatTriangle(void *gfx, s16 shade) {
    s32 firstVtx;
    s32 vtxByteOff;
    s32 vtxIdx;
    void *cmdPtr;
    void *dlPtr0;
    void *dlPtr1;
    void *dlPtr2;
    void *dlPtr3;
    void *dlPtr4;
    void *dlPtr5;
    s32 w0;

    if (!(*(u16 *)((char *)gfx + 0x78) & 1)) {
        dlPtr0 = *(void **)((char *)gfx + 0x14);
        *(u16 *)((char *)gfx + 0x78) |= 1U;
        *(void **)((char *)gfx + 0x14) = (void *)(dlPtr0 + 8);
        *(s32 *)((char *)dlPtr0 + 0) = 0xE7000000;
        *(s32 *)((char *)dlPtr0 + 4) = 0;
        dlPtr1 = *(void **)((char *)gfx + 0x14);
        *(void **)((char *)gfx + 0x14) = (void *)(dlPtr1 + 8);
        *(s32 *)((char *)dlPtr1 + 0) = 0xE3000A01;
        *(s32 *)((char *)dlPtr1 + 4) = 0;
        dlPtr2 = *(void **)((char *)gfx + 0x14);
        *(void **)((char *)gfx + 0x14) = (void *)(dlPtr2 + 8);
        *(s32 *)((char *)dlPtr2 + 0) = 0xD7000000;
        *(s32 *)((char *)dlPtr2 + 4) = 0;
        dlPtr3 = *(void **)((char *)gfx + 0x14);
        *(void **)((char *)gfx + 0x14) = (void *)(dlPtr3 + 8);
        *(s32 *)((char *)dlPtr3 + 0) = 0xFCFFFFFF;
        *(s32 *)((char *)dlPtr3 + 4) = 0xFFFE793C;
        dlPtr4 = *(void **)((char *)gfx + 0x14);
        *(void **)((char *)gfx + 0x14) = (void *)(dlPtr4 + 8);
        *(s32 *)((char *)dlPtr4 + 0) = 0xD9E0F9FA;
        *(s32 *)((char *)dlPtr4 + 4) = 0;
        dlPtr5 = *(void **)((char *)gfx + 0x14);
        *(void **)((char *)gfx + 0x14) = (void *)(dlPtr5 + 8);
        *(s32 *)((char *)dlPtr5 + 0) = 0xD9FFFFFF;
        *(s32 *)((char *)dlPtr5 + 4) = 0x200005;
    }
    firstVtx = (u16)dlReserveVertices(gfx, 3);
    vtxByteOff = firstVtx * 0x10;
    *(s16 *)((char *)(vtxByteOff + *(s32 *)((char *)gfx + 0x70)) + 4) = shade;
    *(s16 *)((char *)(vtxByteOff + *(s32 *)((char *)gfx + 0x70)) + 0x14) = shade;
    *(s16 *)((char *)(vtxByteOff + *(s32 *)((char *)gfx + 0x70)) + 0x24) = shade;
    *(s16 *)((char *)(vtxByteOff + *(s32 *)((char *)gfx + 0x70)) + 6) = 0;
    *(s16 *)((char *)(vtxByteOff + *(s32 *)((char *)gfx + 0x70)) + 0x16) = 0;
    *(s16 *)((char *)(vtxByteOff + *(s32 *)((char *)gfx + 0x70)) + 0x26) = 0;
    *(u8 *)((char *)(vtxByteOff + *(s32 *)((char *)gfx + 0x70)) + 0xF) = 0xFF;
    *(u8 *)((char *)(vtxByteOff + *(s32 *)((char *)gfx + 0x70)) + 0x1F) = 0xFF;
    *(u8 *)((char *)(vtxByteOff + *(s32 *)((char *)gfx + 0x70)) + 0x2F) = 0xFF;
    cmdPtr = *(void **)((char *)gfx + 0x14);
    vtxIdx = firstVtx & 0x1F;
    *(void **)((char *)gfx + 0x14) = (void *)(cmdPtr + 8);
    w0 = (vtxIdx << 0x11) | ((vtxIdx + 1) << 9) | ((vtxIdx + 2) * 2) | 0x05000000;
    *(s32 *)((char *)cmdPtr + 0) = w0;
    *(s32 *)((char *)cmdPtr + 4) = 0;
    return firstVtx;
}
