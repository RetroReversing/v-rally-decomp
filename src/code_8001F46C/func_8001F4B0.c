#include "common.h"

s32 getTexturePack(void *, s32);
s32 resolvePath(u8 *);
extern u8 gEffectsPath[];
extern u8 stream_state[];

/* Resolves the effects path, then stores the texture pack for the order's name (+0x4C) and
 * copies three flag bytes from the order record (+0xDC, +0x128, +0x174) into stream_state. */
void streamSetOrderPack(void *order)
{
    resolvePath(gEffectsPath);
    *(s32 *)(stream_state + 0x6C22) = getTexturePack((u8 *)order + 0x4C, 0);
    *(s8 *)(stream_state + 0x6C27) = (s8) *(s32 *)((u8 *)order + 0xDC);
    *(s8 *)(stream_state + 0x6C26) = (s8) *(s32 *)((u8 *)order + 0x128);
    *(s8 *)(stream_state + 0x6C28) = (s8) *(s32 *)((u8 *)order + 0x174);
}
