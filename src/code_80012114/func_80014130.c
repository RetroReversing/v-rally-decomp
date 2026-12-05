#include "common.h"

extern void (*D_8009BB1C)(void);
extern u32 *gTimingSampleState;
u64 osGetTime(void);
u64 __udivdi3(u64, u64);

/* Per-tick timing hook: calls the tick callback, then while the sample block has room (count at
 * word 0, last timestamp at words 2-3) appends the time since the last sample, scaled to
 * (now << 6) / 3000, as entry number count (8 bytes each, starting at byte 16). */
void timingSampleAppend(void)
{
    u32 *block;
    u32 *entry;
    u64 now;

    D_8009BB1C();
    if (gTimingSampleState[0] < 4)
    {
        now = osGetTime();
        block = gTimingSampleState;
#ifdef PORT
        entry = (u32 *) ((u8 *) block + block[0] * 8);
#else
        entry = (u32 *) (block[0] * 8 + (u32) block);
#endif
        now = __udivdi3(now << 6, 3000);
        now = now - *(u64 *)(block + 2);
        *(u64 *)(entry + 4) = now;
    }
}
