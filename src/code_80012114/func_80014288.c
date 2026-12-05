#include "common.h"

u64 osGetTime();
u64 __udivdi3(u64,u64);
extern s32 (*D_8009BB18)();
extern char *gTimingSampleState;
static inline char *inline_fn(char *arg0){return arg0;}

/* Per-frame timing sample: calls the frame hook, then while fewer than 8 samples are stored, records
 * the current time (osGetTime ticks scaled by 64 and divided by 3000) and the elapsed time since the
 * last sample. Samples are 8-byte records after a 4-byte count. */
void timingSampleFrame(void)
{
    char *sampleBuf;
    u32 sampleOff;
    char *sampleRec;
    u64 ticks;
    u32 sampleCount, sampleCount2;

    D_8009BB18();
    if (*(u32 *)gTimingSampleState < 8) {
        ticks = osGetTime();
        sampleBuf = gTimingSampleState;
        sampleCount = *(u32 *)sampleBuf;
        sampleOff = sampleCount;
        *(u32 *)sampleBuf = sampleOff + 1;
#ifdef PORT
        sampleRec = inline_fn(sampleBuf + sampleOff * 8);
#else
        sampleOff = (u32)inline_fn(sampleBuf + sampleOff * 8);
#endif
        ticks = __udivdi3(ticks << 6, 0xBB8);
#ifdef PORT
        sampleRec = sampleRec + 0x50;
#else
        sampleRec = (char *)sampleOff + 0x50;
#endif
        *(u64 *)sampleRec = ticks - *(u64 *)(sampleBuf + 8);
        ticks = osGetTime();
        sampleBuf = gTimingSampleState;
        sampleCount2 = *(u32 *)sampleBuf;
        sampleOff = sampleCount2;
#ifdef PORT
        sampleRec = sampleBuf + sampleOff * 8;
#else
        sampleOff = (u32)(sampleBuf + sampleOff * ((unsigned long long)8));
#endif
        ticks = __udivdi3(ticks << 6, 0xBB8);
#ifdef PORT
        *(u64 *)(sampleRec + 0x10) = ticks - *(u64 *)(sampleBuf + 8);
#else
        *(u64 *)((char *)sampleOff + 0x10) = ticks - *(u64 *)(sampleBuf + 8);
#endif
    }
}
