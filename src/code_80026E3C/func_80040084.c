#include "common.h"

typedef void (*SpriteHook)(void *);
s32 getTexturePack();
void *spriteCreate(void *, s16, s16, s32, SpriteHook, s32);
s32 str_ncasecmp();
void spriteNoopHook(void *);
void spriteInitHook(void *);
extern char strMenu[];
extern char D_800A4C08[];
extern char stream_state[];

/* Creates the sprite for a named object at objRecord (its name sits at +0x4C) and stores the name's texture id at sprite+0xA4. Objects of type 7 are matched against a second tag table. Returns NULL when no tag matches. */
void *spawnNamedSprite(void *parentObj, s32 objRecord, s32 spriteFlags) {
    void *sprite;
    s32 nameTexId;
    s32 nameArg;

    sprite = NULL;
    if (*(u16 *)(*(char **)(stream_state + 0x32F2) + 0x1E) != 7) {
        if (str_ncasecmp(strMenu, objRecord + 0x4C, 4) == 0) {
            sprite = ((void *)spriteCreate(parentObj, 0, 0, spriteFlags & 0xFFFF, spriteInitHook, 1));
        } else {
            sprite = ((void *)spriteCreate(parentObj, 0, 0, spriteFlags & 0xFFFF, (SpriteHook)(0), 1));
        }
        *(s32 *)((char *)sprite + 0xA4) = getTexturePack(objRecord + 0x4C, 0);
    } else {
        nameArg = objRecord + 0x4C;
        if (str_ncasecmp(strMenu, nameArg, 4) == 0) {
            sprite = ((void *)spriteCreate(parentObj, 0, 0, spriteFlags & 0xFFFF, spriteInitHook, 1));
            *(s32 *)((char *)sprite + 0xA4) = getTexturePack(nameArg, 0);
        } else if (str_ncasecmp(D_800A4C08, nameArg, 4) == 0) {
            nameTexId = getTexturePack(nameArg, 0);
            sprite = ((void *)spriteCreate(parentObj, 0, 0, spriteFlags & 0xFFFF, spriteNoopHook, 1));
            *(s32 *)((char *)sprite + 0xA4) = nameTexId;
        }
    }
    return sprite;
}
