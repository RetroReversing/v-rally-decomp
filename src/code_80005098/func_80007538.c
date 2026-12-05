#include "common.h"

/* Fills one 16-byte entry of the table at obj+0x70, for entry index idx: the x and y
   s16 values at +0 and +2, and the low halves of the six values after them at
   +0x10, +0x12, +0x20, +0x22, +0x30 and +0x32. */
void objSetTableEntry(void *obj, s32 idx, s16 x, s16 y, s32 lo10, s32 lo12, s32 lo20, s32 lo22, s32 lo30, s32 lo32)
{
    u32 entryOffset;

    entryOffset = (u16)idx * 16;
#ifdef PORT
    *(s16 *)(entryOffset + *(u8 **)((u8 *)obj + 0x70)) = x;
    *(s16 *)(entryOffset + *(u8 **)((u8 *)obj + 0x70) + 2) = y;
    *(u16 *)(entryOffset + *(u8 **)((u8 *)obj + 0x70) + 0x10) = ((u16 *)&lo10)[1];
    *(u16 *)(entryOffset + *(u8 **)((u8 *)obj + 0x70) + 0x12) = ((u16 *)&lo12)[1];
    *(u16 *)(entryOffset + *(u8 **)((u8 *)obj + 0x70) + 0x20) = ((u16 *)&lo20)[1];
    *(u16 *)(entryOffset + *(u8 **)((u8 *)obj + 0x70) + 0x22) = ((u16 *)&lo22)[1];
    *(u16 *)(entryOffset + *(u8 **)((u8 *)obj + 0x70) + 0x30) = ((u16 *)&lo30)[1];
    *(u16 *)(entryOffset + *(u8 **)((u8 *)obj + 0x70) + 0x32) = ((u16 *)&lo32)[1];
#else
    *(s16 *)(entryOffset + *(u32 *)((u8 *)obj + 0x70)) = x;
    *(s16 *)(entryOffset + *(u32 *)((u8 *)obj + 0x70) + 2) = y;
    *(u16 *)(entryOffset + *(u32 *)((u8 *)obj + 0x70) + 0x10) = ((u16 *)&lo10)[1];
    *(u16 *)(entryOffset + *(u32 *)((u8 *)obj + 0x70) + 0x12) = ((u16 *)&lo12)[1];
    *(u16 *)(entryOffset + *(u32 *)((u8 *)obj + 0x70) + 0x20) = ((u16 *)&lo20)[1];
    *(u16 *)(entryOffset + *(u32 *)((u8 *)obj + 0x70) + 0x22) = ((u16 *)&lo22)[1];
    *(u16 *)(entryOffset + *(u32 *)((u8 *)obj + 0x70) + 0x30) = ((u16 *)&lo30)[1];
    *(u16 *)(entryOffset + *(u32 *)((u8 *)obj + 0x70) + 0x32) = ((u16 *)&lo32)[1];
#endif
}
