#include "common.h"

extern s32 gTimingRingIndex;
extern void *gTimingRingActive;
extern void *gTimingSampleState;
extern char gTimingRing[];
extern s32 (*gTimingHook)();
u64 osGetTime();
u64 __udivdi3();
static inline int nextSlotIndex(s32 index)
{
  return (index + 1) & 3;
}

/* Advances a four-entry ring of 0x118-byte records. Calls the hook at gTimingHook,
 * makes the current slot the active one, clears the next slot's two header words,
 * and stores the elapsed time (osGetTime scaled to 1/3000 units) in the active record. */
/* Advances the four-entry timing ring, runs the timing hook, and stores the scaled elapsed time in the active record. */ void timingRingPush(void)
{
  char *ring;
  s32 slotIdx;
  void *slot;
  void *nextSlot;
  void *curSlot;
  u64 time64;
  gTimingHook();
  ring = gTimingRing;
  slotIdx = gTimingRingIndex;
  slot = ring + (slotIdx * 0x118);
  slotIdx = nextSlotIndex(slotIdx);
  gTimingRingActive = slot;
  nextSlot = ring + (slotIdx * 0x118);
  gTimingRingIndex = slotIdx;
  gTimingSampleState = nextSlot;
  ((s32 *) nextSlot)[1] = 0;
  ((s32 *) nextSlot)[0] = 0;
  do
  {
    time64 = osGetTime(ring);
  }
  while (0);
  curSlot = gTimingSampleState;
  *((u64 *) (((char *) curSlot) + 8)) = __udivdi3(time64 << 6, (u64) 0xBB8);
}
