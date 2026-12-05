#include "common.h"

typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

void *createRectTracker(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);
M2C_UNK view_set_rect(void *, s32);
M2C_UNK view_get_ctx_id(void *);
M2C_UNK objStepAndSwapBuffers(s32, void *);
M2C_UNK streamObjDestroy(void *);
M2C_UNK streamInitBuffers(s32, s32);
M2C_UNK view_gfx_setup(void *);
M2C_UNK drawObjectFillAndZRects(void *, s32, M2C_UNK);
M2C_UNK runResultsScreen(void);
s32 taskOpen(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK orderEntryRelease(s32);
M2C_UNK taskRecvMsg(s32);
extern s32 gSceneSlot0;
extern s32 gSceneSlot1;
extern u8 gSelectResetPending;
extern u8 gSelectResetFlag;
extern u8 select_reset_requested;
extern M2C_UNK stream_state;

/* Start-up step for the game screen. If any of the three reset flag bytes is set and
   the state at stream_state+0x32F2 (+0x1E) is not 8, it calls runResultsScreen and
   stops. Otherwise it opens two tasks, builds the screen rect tracker, runs its setup
   sequence, then waits for the tasks and frees them. */
void gameScreenStart(void) {
    s32 taskA;
    s32 taskB;
    void *screenObj;

    if (((gSelectResetFlag != 0) || (gSelectResetPending != 0) || (select_reset_requested != 0)) && (M2C_FIELD(M2C_FIELD(&stream_state, void **, 0x32F2), u16 *, 0x1E) != 8)) {
        runResultsScreen();
        return;
    }
    taskA = taskOpen(6, 2, 1);
    taskB = taskOpen(9, 2, 0x10);
    screenObj = createRectTracker(gSceneSlot0, 0, 0xBB8, 0xBB8, 0);
    M2C_FIELD(screenObj, s8 *, 0x10) = 0;
    M2C_FIELD(screenObj, s8 *, 0x11) = 0;
    M2C_FIELD(screenObj, s8 *, 0x12) = 0;
    view_gfx_setup(screenObj);
    view_set_rect(screenObj, gSceneSlot0);
    view_get_ctx_id(screenObj);
    drawObjectFillAndZRects(screenObj, gSceneSlot0, 0);
    M2C_FIELD(&stream_state, s8 *, 0x5BA6) = 1;
    objStepAndSwapBuffers(gSceneSlot0, screenObj);
    taskRecvMsg(taskB);
    streamInitBuffers(gSceneSlot0, gSceneSlot1);
    taskRecvMsg(taskA);
    streamInitBuffers(gSceneSlot0, gSceneSlot1);
    taskRecvMsg(taskA);
    streamInitBuffers(gSceneSlot0, gSceneSlot1);
    taskRecvMsg(taskA);
    streamObjDestroy(screenObj);
    orderEntryRelease(taskB);
    orderEntryRelease(taskA);
}
