#include "common.h"

extern s32 D_800C6F14;
extern s32 D_800C5CF0;
extern s32 D_800C358C;
#ifdef PORT
extern void *D_800A1B80;
#else
extern s32 D_800A1B80;
#endif
extern void *D_800C80C0;
s32 taskOpen(s32, s32, s32);
s32 create_thread_on_ctx(void *, s32, s32, s32);
void padPollLoop(void);
void initRumblePaks(void);

/* Sets up two handles with taskOpen, starts the worker thread padPollLoop on a 0x2000-byte
 * stack, and swaps in initRumblePaks as the callback at D_800C80C0, saving the previous callback in D_800A1B80. */
void taskSetupWorker(void)
{
#ifdef PORT
    void *old;
#else
    s32 old;
#endif

    D_800C6F14 = taskOpen(0xC, 3, 8);
    D_800C5CF0 = taskOpen(0xC, 4, 8);
    D_800C358C = create_thread_on_ctx(padPollLoop, 0x2000, 0x74, 0);
#ifdef PORT
    old = D_800C80C0;
#else
    old = (s32) D_800C80C0;
#endif
    D_800C80C0 = initRumblePaks;
    D_800A1B80 = old;
}
