#include "common.h"

extern s32 (*D_8009BB14)();
extern u32 *gTimingSampleState;
u64 osGetTime();
u64 __udivdi3(u64 a, u64 b);

/* Samples the OS clock into the current slot of the timing ring (gTimingSampleState) when the
 * object is active (state != 4) and the ring is not full. */
void timingRingSample(void *obj)
{
    u32 *ring;
    u8 *slot;
    u64 now;
    u64 elapsed;

    D_8009BB14();
    if (obj != NULL && *(u16 *)((u8 *)obj + 0x48) != 4 && *gTimingSampleState < 8) {
        now = osGetTime();
        ring = gTimingSampleState;
#ifdef PORT
        slot = (u8 *)ring + ring[0] * 8;
#else
        slot = (u8 *)(ring[0] * 8 + (u32)ring);
#endif
        elapsed = __udivdi3(now << 6, 0xBB8);
        elapsed = elapsed - *(u64 *)(ring + 2);
        *(u64 *)(slot + 0x90) = elapsed;
    }
}
