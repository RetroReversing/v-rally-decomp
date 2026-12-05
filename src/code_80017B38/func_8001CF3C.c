#include "common.h"

extern s32 gTrackFillParams;
extern s32 sTrackFillSavedA;
extern s32 sTrackFillSavedB;

/* Store object state offsets 0x90 and 0xDC into global state variables */
/* Copies the fill parameters (object fields 0x90 and 0xDC) into the track fill globals. */ void captureTrackFillParams(u8 *obj) {
    gTrackFillParams = *(s32 *)(obj + 0x90);
    sTrackFillSavedA = *(s32 *)(obj + 0x90);
    sTrackFillSavedB = *(s32 *)(obj + 0xDC);
}
