#include "common.h"

extern s32 gTimerEffectBusy;
extern s32 gFrameCounter;
extern void *gRecords;

/* Per-frame tick: advances the frame counter gFrameCounter up to its cap of
 * 100000, also while the record's mode at +0x1E is not 8, and counts
 * gTimerEffectBusy down to zero. */
/* Per-frame tick: advances gFrameCounter up to 100000 (also while the record mode at +0x1E is not 8) and counts gTimerEffectBusy down to zero. */ void tickFrameCounters(void) {
    if ((*(u16 *)((char *)gRecords + 0x1E) != 8) || (gFrameCounter != 0x186A0)) {
        gFrameCounter += 1;
    }
    if (gTimerEffectBusy != 0) {
        gTimerEffectBusy -= 1;
    }
}
