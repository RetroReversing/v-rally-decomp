#include "common.h"

s32 streamObjDestroy(s32);
s32 scene_teardown();
s32 streamFreeMainPair();
extern s32 gPendingStreamObj;
extern s32 gPrevVideoHandler;
extern s32 stream_state;

/* Per-frame scene step: publishes the previous video handler to the stream state, frees any pending
 * stream object, and tears the scene down once streamFreeMainPair reports completion. Returns the
 * completion flag. */
s32 sceneStep(void)
{
    s32 sceneDone;

    *(s32 *)((s8 *)&stream_state + 0x7E12) = (s32) gPrevVideoHandler;
    if (gPendingStreamObj != 0)
    {
        streamObjDestroy(gPendingStreamObj);
        gPendingStreamObj = 0;
    }
    sceneDone = streamFreeMainPair();
    if (sceneDone & 0xFF)
    {
        sceneDone = scene_teardown();
    }
    return sceneDone & 0xFF;
}
