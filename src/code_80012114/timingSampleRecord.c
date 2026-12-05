#include "common.h"

u64 osGetTime(void);
u64 __udivdi3(u64, u64);
extern char *gTimingSampleState;

/* Timing sample: while the sample block holds fewer than four samples (count at +4, last
 * timestamp at +8, 8-byte sample slots from +0xF0), stores the time since the last one, as
 * (now << 6) / 3000 minus the last timestamp, in the next free slot and advances the count. */
void timingSampleRecord(void)
{
  char *block;
  char *slot;
  u32 idx;
  u64 now;
  u64 elapsed;
  if ((*((u32 *) (gTimingSampleState + 4))) < 4)
  {
    now = osGetTime();
    block = gTimingSampleState;
    idx = *((u32 *) (block + 4));
    *((u32 *) (block + 4)) = idx + 1;
#ifdef PORT
    slot = block + idx * 8;
#else
    slot = (char *) (idx * 8);
    slot = block + ((u32) slot);
#endif
    elapsed = __udivdi3(now << 6, 3000);
    elapsed = elapsed - (*((u64 *) (block + 8)));
    *((u64 *) (slot + 0xF0)) = elapsed;
  }
}
