#include "common.h"

/* Writes three consecutive 16-byte records of the table at obj->+0x70, starting at recIndex.
 * Each record's bytes at +0xC, +0xD, +0xE are set from the arguments: rec0* goes to recIndex,
 * rec1* to recIndex+1, rec2* to recIndex+2. */
void objSetThreeTableRecords(void *obj, u16 recIndex, s8 rec0a, s8 rec0b, u8 rec0c, u8 rec1a, u8 rec1b, u8 rec1c, u8 rec2a, u8 rec2b, u8 rec2c) {
    s32 off;

    off = (recIndex & 0xFFFF) * 0x10;
    *(s8 *)(off + *(s32 *)((char *)obj + 0x70) + 0xC) = rec0a;
    *(s8 *)(off + *(s32 *)((char *)obj + 0x70) + 0xD) = rec0b;
    *(u8 *)(off + *(s32 *)((char *)obj + 0x70) + 0xE) = rec0c;
    *(u8 *)(off + *(s32 *)((char *)obj + 0x70) + 0x1C) = rec1a;
    *(u8 *)(off + *(s32 *)((char *)obj + 0x70) + 0x1D) = rec1b;
    *(u8 *)(off + *(s32 *)((char *)obj + 0x70) + 0x1E) = rec1c;
    *(u8 *)(off + *(s32 *)((char *)obj + 0x70) + 0x2C) = rec2a;
    *(u8 *)(off + *(s32 *)((char *)obj + 0x70) + 0x2D) = rec2b;
    *(u8 *)(off + *(s32 *)((char *)obj + 0x70) + 0x2E) = rec2c;
}
