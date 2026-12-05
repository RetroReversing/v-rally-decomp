#include "common.h"

s32 flag_test_bit0();
s32 getTexturePack();
s32 orderPoolInitOnce();
void *poolAllocNode();
s32 resolvePath();
extern char gMapEnvSpritesPath[];
extern char gOrderState[];

/* Makes sure the order pool is set up, resolves the sprite path, then appends a 0x14-byte texture record holding the pack pointer and four state bytes. */
void orderAddTextureRecord(s32 packId, s8 recMode, s8 flagA, s8 flagB, u8 flagC) {
    s32 texPack;
    void *rec;

    if (flag_test_bit0(gOrderState + 0x73E8) == 0) {
        orderPoolInitOnce();
    }
    resolvePath(&gMapEnvSpritesPath);
    texPack = getTexturePack(packId, 0);
    rec = poolAllocNode(*(s32 *)(gOrderState + 0x2354), 0x14);
    *(s32 *)((char *)rec + 0xC) = texPack;
    *(s8 *)((char *)rec + 0x10) = recMode;
    *(s8 *)((char *)rec + 0x11) = flagA;
    *(s8 *)((char *)rec + 0x12) = flagB;
    *(u8 *)((char *)rec + 0x13) = flagC;
}
