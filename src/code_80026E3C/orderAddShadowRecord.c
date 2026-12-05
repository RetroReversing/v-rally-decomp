#include "common.h"

s32 flag_test_bit0();
s32 getTexturePack();
s32 orderPoolInitShadow();
void *poolAllocNode();
s32 resolvePath();
extern char gShadowSpritesPath[];
extern char gOrderState[];

/* Resolves the shadow sprite path, loads the texture pack for pack_id (running the pool setup first if
   the state at gOrderState+0x73C0 is not ready), then appends a 0x14-byte record holding the pack and
   three colour bytes; its fourth byte is zero. */
void orderAddShadowRecord(s32 packId, s8 red, s8 green, s8 blue) {
    s32 texPack;
    void *rec;

    if (flag_test_bit0(gOrderState + 0x73C0) == 0) {
        orderPoolInitShadow();
    }
    resolvePath(&gShadowSpritesPath);
    texPack = getTexturePack(packId, 0);
    rec = poolAllocNode(*(s32 *)(gOrderState + 0x87F4), 0x14);
    *(s32 *)((char *)rec + 0xC) = texPack;
    *(s8 *)((char *)rec + 0x10) = red;
    *(s8 *)((char *)rec + 0x11) = green;
    *(s8 *)((char *)rec + 0x12) = blue;
    *(s8 *)((char *)rec + 0x13) = 0;
}
