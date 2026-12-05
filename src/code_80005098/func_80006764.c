#include "common.h"

/* Writes one 16-byte record of the table at obj+0x70 (recordIndex selects the record):
 * x and y at +0 and +2, then the high halfword of each of the four values at
 * +0x10, +0x12, +0x20 and +0x22. */
void writeTableRecord(void *obj, s32 recordIndex, s16 x, s16 y, s32 val0, s32 val1, s32 val2, s32 val3)
{
    u32 off;

    off = (u16)recordIndex * 16;
#ifdef PORT
    *(s16 *)(off + *(u8 **)((u8 *)obj + 0x70)) = x;
    *(s16 *)(off + *(u8 **)((u8 *)obj + 0x70) + 2) = y;
    *(u16 *)(off + *(u8 **)((u8 *)obj + 0x70) + 0x10) = ((u16 *)&val0)[1];
    *(u16 *)(off + *(u8 **)((u8 *)obj + 0x70) + 0x12) = ((u16 *)&val1)[1];
    *(u16 *)(off + *(u8 **)((u8 *)obj + 0x70) + 0x20) = ((u16 *)&val2)[1];
    *(u16 *)(off + *(u8 **)((u8 *)obj + 0x70) + 0x22) = ((u16 *)&val3)[1];
#else
    *(s16 *)(off + *(u32 *)((u8 *)obj + 0x70)) = x;
    *(s16 *)(off + *(u32 *)((u8 *)obj + 0x70) + 2) = y;
    *(u16 *)(off + *(u32 *)((u8 *)obj + 0x70) + 0x10) = ((u16 *)&val0)[1];
    *(u16 *)(off + *(u32 *)((u8 *)obj + 0x70) + 0x12) = ((u16 *)&val1)[1];
    *(u16 *)(off + *(u32 *)((u8 *)obj + 0x70) + 0x20) = ((u16 *)&val2)[1];
    *(u16 *)(off + *(u32 *)((u8 *)obj + 0x70) + 0x22) = ((u16 *)&val3)[1];
#endif
}
