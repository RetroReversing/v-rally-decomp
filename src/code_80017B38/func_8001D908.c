#include "common.h"

s32 orderAddTextureRecord(void *, u8, u8, u8, s32);

/* Registers the object's record (its embedded block at +0x4C) with orderAddTextureRecord, passing
 * the four state bytes stored at +0xDF, +0x12B, +0x177 and the word at +0x1C3. */
/* Registers the object's embedded block (+0x4C) as a texture record, passing its four state bytes (+0xDF, +0x12B, +0x177, +0x1C3). */ void addObjectTextureRecord(void *obj)
{
    orderAddTextureRecord((char *)obj + 0x4C, *(u8 *)((char *)obj + 0xDF), *(u8 *)((char *)obj + 0x12B),
                  *(u8 *)((char *)obj + 0x177), (s32)*(u8 *)((char *)obj + 0x1C3));
}
