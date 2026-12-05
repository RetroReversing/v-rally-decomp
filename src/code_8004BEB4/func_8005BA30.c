#include "common.h"

extern s32 gSceneSlot0;
extern u8 *gCamera;
s32 objStepAndSwapBuffers(s32,s32);
s32 sceneStreamInitAndSwap(void);
s32 view_gfx_setup(s32);
s32 drawObjectFillAndZRects(s32,s32,s32);
s32 taskOpen(s32,s32,s32);
s32 orderEntryRelease(s32);
s32 taskRecvMsg(s32);

/* Runs the two draw passes for the frame. Each pass sets up the view from the
 * camera, runs the draw step, and waits for both task messages; the two message
 * ids are released after the second pass. */
void renderTwoPasses(void) {
    s32 msgA;
    s32 msgB;
    s32 v;
    u8 counter;

    counter = 0;
    msgA = taskOpen(6, 2, 1);
    msgB = taskOpen(9, 2, 8);
    do {
        view_gfx_setup(*(s32 *)(gCamera + 0x178));
        drawObjectFillAndZRects(*(s32 *)(gCamera + 0x178), gSceneSlot0, 0);
        objStepAndSwapBuffers(gSceneSlot0, *(s32 *)(gCamera + 0x178));
        taskRecvMsg(msgB);
        sceneStreamInitAndSwap();
        taskRecvMsg(msgA);
        v = ++counter;
    } while (v != 2);
    orderEntryRelease(msgA);
    orderEntryRelease(msgB);
}
