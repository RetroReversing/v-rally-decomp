#include "common.h"

u64 osGetTime(void);
u64 __udivdi3(u64, u64);
extern char *gTimingSampleState;

/* Records a time sample: while fewer than four samples are stored, writes the elapsed time since the
 * base value at +8 (scaled from osGetTime to a 3000-unit tick count) into the next sample slot. */
void timingRecordSample(void)
{
    char *sampleState;
    char *slot;
    u32 count;
    u64 now;
    u64 elapsed;

    if (*(u32 *)(gTimingSampleState + 4) < 4) {
        now = osGetTime();
        sampleState = gTimingSampleState;
        count = *(u32 *)(sampleState + 4);
#ifdef PORT
        slot = sampleState + count * 8;
#else
        slot = (char *) (count * 8);
        slot = sampleState + (u32) slot;
#endif
        elapsed = __udivdi3(now << 6, 3000);
        elapsed = elapsed - *(u64 *)(sampleState + 8);
        *(u64 *)(slot + 0xD0) = elapsed;
    }
}
