#include "common.h"

extern signed char D_800C8200;
extern short D_800C8202;
extern int gOverlayResA;
extern int gOverlayRectA;
extern int gOverlayResB;
extern int gOverlayRectB;
extern unsigned char gOverlayMode;
extern int gOverlayTexPack;
extern unsigned short D_800C8236;
extern char stream_state[];
extern char D_8009BA70[];
extern char D_800A40BC[];
extern char D_800A40C4[];
extern char D_800A40D0[];
extern char D_800A40DC[];

s32 rectSetCreate();
void rectSetSetItemPos();
void rectSetSetScale(s32, f32, f32, f32);
void fontSetColor(void *, s32, s32, s32, u8);
s32 getTexturePack();
void resolvePath();
s32 streamLoadEntryFlush();

/* Menu overlay setup: resets the state block, then builds the two overlay rect sets
 * (the credits and pause resources) at full opacity and positions them. When the mode
 * byte is 5, it also loads the menu sprite pack and stores its handle in gOverlayTexPack. */
void menuOverlaySetup(void *state)
{
    s32 opacity=255;
    void *rect;
    s32 resA;
    s32 rectA;
    s32 resB;
    s32 rectB;

    *(s32 *)((char *)state + 0x8C) = 0;
    *(s16 *)((char *)state + 0x84) = 0;
    D_800C8200 = 0;
    D_800C8202 = 0;
    resolvePath(&D_800A40BC);
    resA = streamLoadEntryFlush(6, &D_800A40C4);
    gOverlayResA = resA;
    rectA = rectSetCreate(resA);
    gOverlayRectA = rectA;
    rectSetSetScale(rectA, 1.0f, 1.0f, 1.0f);
    rect = *(void **)&gOverlayRectA;
    fontSetColor((void *)(rect), (s32)(opacity), (s32)(opacity), (s32)(opacity), (u8)(opacity));
    rectSetSetItemPos(gOverlayRectA, 0x80, 0x30);
    resB = streamLoadEntryFlush(6, &D_800A40D0);
    gOverlayResB = resB;
    rectB = rectSetCreate(resB);
    gOverlayRectB = rectB;
    rectSetSetScale(rectB, 1.0f, 1.0f, 1.0f);
    rect = *(void **)&gOverlayRectB;
    fontSetColor((void *)(rect), (s32)(opacity), (s32)(opacity), (s32)(opacity), (u8)(opacity));
    rectSetSetItemPos(gOverlayRectB, 0x80, 0x33);
    if (gOverlayMode == 5) {
        resolvePath(&D_800A40DC);
        gOverlayTexPack = getTexturePack(*(s32 *)(D_8009BA70 + (D_800C8236 * 4)), 0);
        return;
    }
    gOverlayTexPack = 0;
}
