#include "common.h"

/* Resets the two child objects of obj (pointers at +0x40 and +0x6C): clears their +0x2C and +0x20 fields and sets their +0x34 field to 0x6E. */
void resetObjChildren(void *obj)
{
    *(s32 *)(*(AddrWord *)((u8 *)obj + 0x40) + 0x2C) = 0;
    *(s32 *)(*(AddrWord *)((u8 *)obj + 0x6C) + 0x2C) = 0;
    *(s32 *)(*(AddrWord *)((u8 *)obj + 0x40) + 0x34) = 0x6E;
    *(s32 *)(*(AddrWord *)((u8 *)obj + 0x6C) + 0x34) = 0x6E;
    *(s32 *)(*(AddrWord *)((u8 *)obj + 0x6C) + 0x20) = 0;
    *(s32 *)(*(AddrWord *)((u8 *)obj + 0x40) + 0x20) = 0;
}
