#include "common.h"

/* Fills the work slot dst from a league entry src: the entry index (u16 at +2) goes to dst+0, the entry's byte at +0xE (0x14-byte table at src+0x10) goes to dst+2, and two words at src+8/+0xC go to dst+4/+8. */
void fillWorkSlotFromEntry(void *dst, void *src)
{
    *(u16 *)dst = (u16)*(u16 *)((u8 *)src + 2);
    *((u8 *)dst + 2) = (u8)*(u8 *)(*(AddrWord *)((u8 *)src + 0x10) + ((s16)*(u16 *)((u8 *)src + 2) * 0x14) + 0xE);
    *(s32 *)((u8 *)dst + 4) = (s32)*(s32 *)((u8 *)src + 8);
    *(s32 *)((u8 *)dst + 8) = (s32)*(s32 *)((u8 *)src + 0xC);
}
