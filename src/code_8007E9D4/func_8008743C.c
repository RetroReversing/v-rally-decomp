#include "common.h"

s32 osSetThreadPri(void *thread, s32 pri);
extern void (*gPrevAudioDoneCallback)(void);
extern char gOrderState[];

/* Calls the hook in gPrevAudioDoneCallback, then raises the thread stored at gOrderState+0x2290 to priority 4. */
/* Audio-done callback: calls the previously installed callback, then raises the thread at gOrderState+0x2290 to priority 4. */ void audioDoneCallback(void) {
    gPrevAudioDoneCallback();
    osSetThreadPri(*(void **)(gOrderState + 0x2290), 4);
}
