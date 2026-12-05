#include "common.h"

u64 osGetTime();
u64 __udivdi3();
extern void (*gTimingFrameHook)();
extern u8 *gTimingSampleState;

/* Per-frame timing tick: runs the frame hook, then while fewer than 4 samples are stored, records the
   elapsed time (osGetTime scaled to 1/3000 units, minus the base time at +8) in the sample slot at +0xD0
   of the current sample block. */
void timingSampleTick(void)
{
    u64 nowTime;
    u64 scaledTime;
    u64 baseTime;
    u8 *sampleBlock;
    u8 *sampleSlot;

    gTimingFrameHook();
    if (*((u32 *) (gTimingSampleState + 4)) < 4)
    {
        nowTime = osGetTime();
        sampleBlock = gTimingSampleState;
#ifdef PORT
        sampleSlot = sampleBlock + (*((u32 *) (sampleBlock + 4)) << 3);
#else
        sampleSlot = (u8 *) ((*((u32 *) (sampleBlock + 4)) << 3) + (u32) sampleBlock);
#endif
        scaledTime = __udivdi3(nowTime << 6, (u64) 0xBB8);
        baseTime = *((u64 *) (sampleBlock + 8));
        *((u64 *) (sampleSlot + 0xD0)) = scaledTime - baseTime;
    }
}
