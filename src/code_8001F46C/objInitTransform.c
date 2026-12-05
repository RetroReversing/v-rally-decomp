#include "common.h"

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 scaleMatrixByVec();
s32 mat3x3FromEuler();
extern u8 *gRecords;

/* Initialises the transform of object dst from the source object src: the
 * view scale is derived from src's speed (+0xDC) and the view mode, the
 * rotation and scale vectors are built from it, and the sub-blocks of dst
 * are cleared. */
void objInitTransform(void *srcObj, void *dstObj, s32 unused)
{
    s16 rotAngles[3];
    s32 scaleVec[9];
    s32 srcField90;
    u32 pad_a2;
    s32 speed;
    u16 mode;
    void *subBlk2C;
    void *subBlk0C;
    void *subBlk20;
    void *subBlk34;
    void *subBlk48;
    void *subBlk5C;
    void *subBlk70;
    void *subBlk98;
    void *subBlkAC;
    void *subBlkC0;
    void *subBlkD4;

    pad_a2 = unused;
    subBlk2C = *(void * *)((char *)dstObj + 0x2C);
    *(s32 *)((char *)subBlk2C + 0) = 0;
    *(s32 *)((char *)subBlk2C + 4) = 0x32;
    srcField90 = *(s32 *)((char *)srcObj + 0x90);
    {
        const u8 *recordHdr;
        recordHdr = gRecords;
        *(s32 *)((char *)subBlk2C + 8) = srcField90;
        rotAngles[0] = 0;
        rotAngles[1] = 0;
        rotAngles[2] = 0;
        mode = *(u16 *)(recordHdr + 0x16);
    }
    speed = *(s32 *)((char *)srcObj + 0xDC);
    switch (mode) {                            /* irregular */
    case 0:
        pad_a2 = 0;
        speed -= *(s32 *)((char *)srcObj + 0xDC) / 10;
    case 1:
        break;
    case 2:
        pad_a2 = 0;
        speed += *(s32 *)((char *)srcObj + 0xDC) / 10;
        break;
    }
    M2C_FIELD(*(void * *)((char *)dstObj + 0x84), s32 *, 0x40) = speed;
    M2C_FIELD(*(void * *)((char *)dstObj + 0x84), s32 *, 0x44) = (s32) (0x3E8000 / speed);
    mat3x3FromEuler(&rotAngles[0], *(void * *)((char *)dstObj + 0x84));
    scaleVec[0] = (*(s32 *)((char *)srcObj + 0x128) * speed) / 1000;
    scaleVec[1] = (*(s32 *)((char *)srcObj + 0x174) * speed) / 1000;
    scaleVec[2] = (*(s32 *)((char *)srcObj + 0x1C0) * speed) / 1000;
    scaleMatrixByVec(*(void * *)((char *)dstObj + 0x84), &scaleVec[0]);
    scaleVec[0] = 0x20000 / scaleVec[0];
    scaleVec[1] = 0x20000 / scaleVec[1];
    scaleVec[2] = 0x20000 / scaleVec[2];
    mat3x3FromEuler(&rotAngles[0], *(void * *)((char *)dstObj + 0x84) + 0x20);
    scaleMatrixByVec(*(void * *)((char *)dstObj + 0x84) + 0x20, &scaleVec[0]);
    subBlk0C = *(void * *)((char *)dstObj + 0x2C);
    *(s32 *)((char *)subBlk0C + 0xC) = 0;
    *(s32 *)((char *)subBlk0C + 0x10) = 0;
    *(s32 *)((char *)subBlk0C + 0x14) = 0;
    subBlk20 = *(void * *)((char *)dstObj + 0x2C);
    *(s32 *)((char *)subBlk20 + 0x20) = 0;
    *(s32 *)((char *)subBlk20 + 0x24) = 0;
    *(s32 *)((char *)subBlk20 + 0x28) = 0;
    subBlk34 = *(void * *)((char *)dstObj + 0x2C);
    *(s32 *)((char *)subBlk34 + 0x34) = 0;
    *(s32 *)((char *)subBlk34 + 0x38) = 0;
    *(s32 *)((char *)subBlk34 + 0x3C) = 0;
    subBlk48 = *(void * *)((char *)dstObj + 0x2C);
    *(s32 *)((char *)subBlk48 + 0x48) = 0;
    *(s32 *)((char *)subBlk48 + 0x4C) = 0;
    *(s32 *)((char *)subBlk48 + 0x50) = 0;
    M2C_FIELD(*(void * *)((char *)dstObj + 0x84), s32 *, 0x48) = (s32) *(s32 *)((char *)srcObj + 0x20C);
    M2C_FIELD(*(void * *)((char *)dstObj + 0x2C), s32 *, 0x50) = 0;
    M2C_FIELD(*(void * *)((char *)dstObj + 0x2C), s32 *, 0x4C) = (s32) (*(s32 *)((char *)srcObj + 0x258) << 5);
    subBlk5C = *(void * *)((char *)dstObj + 0x2C);
    *(s32 *)((char *)subBlk5C + 0x5C) = 0;
    *(s32 *)((char *)subBlk5C + 0x60) = 0;
    *(s32 *)((char *)subBlk5C + 0x64) = 0;
    subBlk70 = *(void * *)((char *)dstObj + 0x2C);
    *(s32 *)((char *)subBlk70 + 0x70) = 0;
    *(s32 *)((char *)subBlk70 + 0x74) = 0;
    *(s32 *)((char *)subBlk70 + 0x78) = 0;
    subBlk98 = *(void * *)((char *)dstObj + 0x2C);
    *(s32 *)((char *)subBlk98 + 0x98) = 0;
    *(s32 *)((char *)subBlk98 + 0x9C) = 0;
    *(s32 *)((char *)subBlk98 + 0xA0) = 0;
    subBlkAC = *(void * *)((char *)dstObj + 0x2C);
    *(s32 *)((char *)subBlkAC + 0xAC) = 0;
    *(s32 *)((char *)subBlkAC + 0xB0) = 0;
    *(s32 *)((char *)subBlkAC + 0xB4) = 0;
    subBlkC0 = *(void * *)((char *)dstObj + 0x2C);
    *(s32 *)((char *)subBlkC0 + 0xC0) = 0;
    *(s32 *)((char *)subBlkC0 + 0xC4) = 0;
    *(s32 *)((char *)subBlkC0 + 0xC8) = 0;
    subBlkD4 = *(void * *)((char *)dstObj + 0x2C);
    *(s32 *)((char *)subBlkD4 + 0xD4) = 0;
    *(s32 *)((char *)subBlkD4 + 0xD8) = 0;
    *(s32 *)((char *)subBlkD4 + 0xDC) = 0;
    M2C_FIELD(*(void * *)((char *)dstObj + 0x80), s32 *, 0x388) = (s32) ((speed * 0xA) / 22);
    M2C_FIELD(*(void * *)((char *)dstObj + 0x88), s32 *, 0x84) = 0;
}
