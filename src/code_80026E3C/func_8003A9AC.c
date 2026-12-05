#include "common.h"

typedef void (*SpriteHook)(void *);
extern s32 gCamera;
s32 getTexturePack();
void *spriteCreate(void *, s16, s16, s32, SpriteHook, s32);
extern void spriteCopyParentState(void *);

/* Spawns a row of sprites under parent at (x, y): three rounds, each adding a sprite with the
 * hook argument and stepping x by 7. Round 1 adds a second sprite with the default hook
 * (spriteCopyParentState) at a 4-unit step. Each sprite records the timer, the camera and,
 * if given, a 4-byte colour. */
void spawnSpriteRow(void *parent, s32 x, s32 y, SpriteHook hook, s32 timerOffset, u16 flags, u8 *color)
{
    s32 spriteX;
    s32 spriteY;
    s32 timerVal;
    u32 round;
    u16 spriteFlags;
    u8 *spr;
    SpriteHook spriteHook;
    s32 texPack;
    s32 camera;

    spriteX = x;
    spriteHook = hook;
    spriteFlags = flags;
    spriteY = (s16)y;
    timerVal = timerOffset + 0x4C;
    round = 0;
    do {
        spr = ((void *)spriteCreate(parent, (s16)spriteX, (s16)spriteY, 2, (SpriteHook)(spriteHook), 0));
        *(u16 *)(spr + 0x78) = round;
        texPack = getTexturePack(timerVal, 0);
        camera = gCamera;
        spriteX += 7;
        *(s32 *)(spr + 0xA4) = texPack;
        *(u16 *)(spr + 0x76) = spriteFlags;
        *(s32 *)(spr + 0xA8) = camera;
        if (color != NULL) {
            spr[0x90] = color[0];
            spr[0x91] = color[1];
            spr[0x92] = color[2];
            spr[0x93] = color[3];
        }
        if (round == 1) {
            spr = ((void *)spriteCreate(parent, (s16)spriteX, (s16)spriteY, 2, spriteCopyParentState, 0));
            texPack = getTexturePack(timerVal, 0);
            camera = gCamera;
            spriteX += 4;
            *(s32 *)(spr + 0xA4) = texPack;
            *(u16 *)(spr + 0x76) = spriteFlags;
            *(s16 *)(spr + 0x7A) = 0xC;
            *(s32 *)(spr + 0xA8) = camera;
            if (color != NULL) {
                spr[0x90] = color[0];
                spr[0x91] = color[1];
                spr[0x92] = color[2];
                spr[0x93] = color[3];
            }
        }
        round++;
    } while (round < 3);
}
