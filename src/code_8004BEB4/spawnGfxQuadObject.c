#include "common.h"

void *poolAllocNode(s32, s32);
extern void gfxQuadTickAndFlag(void);
extern void drawGfxQuad(void);

/* Allocates a 0x58-byte object and copies the source object's fields into it at fixed
 * offsets. Sets all of its colour bytes to 0xFF and installs the two callbacks. */
/* Allocates a 0x58-byte object and copies the source object's fields into it at fixed offsets. Sets all of its colour bytes to 0xFF and installs the two callbacks. */ void spawnGfxQuadObject(s32 poolId, s8 *srcObj)
{
    s8 *newObj;
    s32 srcField3D4;
    u8 fillByte;

    newObj = poolAllocNode(poolId, 0x58);
    *(s32 *)(newObj + 0x10) = *(s32 *)(srcObj + 0x90);
    *(s32 *)(newObj + 0x20) = *(s32 *)(srcObj + 0xDC);
    *(s32 *)(newObj + 0x30) = *(s32 *)(srcObj + 0x128);
    *(s32 *)(newObj + 0x14) = *(s32 *)(srcObj + 0x174);
    *(s32 *)(newObj + 0x24) = *(s32 *)(srcObj + 0x1C0);
    *(s32 *)(newObj + 0x34) = *(s32 *)(srcObj + 0x20C);
    *(s32 *)(newObj + 0x18) = *(s32 *)(srcObj + 0x258);
    *(s32 *)(newObj + 0x28) = *(s32 *)(srcObj + 0x2A4);
    *(s32 *)(newObj + 0x38) = *(s32 *)(srcObj + 0x2F0);
    *(s32 *)(newObj + 0x1C) = *(s32 *)(srcObj + 0x33C);
    *(s32 *)(newObj + 0x2C) = *(s32 *)(srcObj + 0x388);
    srcField3D4 = *(s32 *)(srcObj + 0x3D4);
    fillByte = 0xFF;
    *(u8 *)(newObj + 0x40) = fillByte;
    *(u8 *)(newObj + 0x44) = fillByte;
    *(u8 *)(newObj + 0x48) = fillByte;
    *(u8 *)(newObj + 0x4C) = fillByte;
    *(u8 *)(newObj + 0x41) = fillByte;
    *(u8 *)(newObj + 0x45) = fillByte;
    *(u8 *)(newObj + 0x49) = fillByte;
    *(u8 *)(newObj + 0x4D) = fillByte;
    *(u8 *)(newObj + 0x42) = fillByte;
    *(s32 *)(newObj + 0x3C) = srcField3D4;
    *(u8 *)(newObj + 0x46) = fillByte;
    *(u8 *)(newObj + 0x4A) = fillByte;
    *(u8 *)(newObj + 0x4E) = fillByte;
    *(u8 *)(newObj + 0x43) = fillByte;
    *(u8 *)(newObj + 0x47) = fillByte;
    *(u8 *)(newObj + 0x4B) = fillByte;
    *(u8 *)(newObj + 0x4F) = fillByte;
    *(s32 *)(newObj + 0xC) = 1;
    *(void (**)(void))(newObj + 0x54) = gfxQuadTickAndFlag;
    *(void (**)(void))(newObj + 0x50) = drawGfxQuad;
}
