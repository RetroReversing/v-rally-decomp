#include "common.h"

extern char gTimingRing[];
#ifdef PORT
extern char *gTimingRingActive;
#else
extern s32 gTimingRingActive;
#endif
extern u32 gTimingRingIndex;
extern s32 *gTimingSampleState;
extern s32 D_800C7930;
extern void *D_800C80C8;
extern void *D_800C80CC;
extern void *D_800C8060;
extern void *D_800C8058;
extern void *D_8009BB14;
extern void *D_8009BB18;
extern void *D_8009BB1C;
extern void *gTimingHook;
u64 osGetTime(void *);
u64 __udivdi3(u64, u64);
void timingRingSample(void);
void timingSampleFrame(void);
void timingSampleAppend(void);
void timingRingPush(void);

/* Moves the 4-slot timing ring on to its next record (0x118 bytes each), clears its
   first two words, and stores the current time in it, scaled to 3000 units. The four
   callback slots are shifted down by one: the old values go to the backup slots and
   the new handlers take the live ones. */
void timing_ring_push(void)
{
  u32 idx;
  u64 ret;
  s32 *rec;
  char *base;
  s32 *new_var;
  void *a2;
  void *a3;
  void *t0;
  void *t1;
  base = gTimingRing;
  D_800C7930++;
  idx = *((u32 *) 0x800b727c);
#ifdef PORT
  gTimingRingActive = (idx * 0x118) + base;
#else
  gTimingRingActive = (s32) ((idx * 0x118) + base);
#endif
  gTimingRingIndex = 1;
  gTimingRingIndex = (idx + gTimingRingIndex) & 3;
  rec = (s32 *) (base + (gTimingRingIndex * 0x118));
  gTimingSampleState = rec;
  rec[1] = 0;
  rec[0] = 0;
  ret = osGetTime(base);
  ret = __udivdi3(ret << 6, 0xBB8);
  new_var = gTimingSampleState;
  a2 = D_800C80C8;
  a3 = D_800C80CC;
  t0 = D_800C8060;
  t1 = D_800C8058;
  D_800C80C8 = timingRingSample;
  D_800C80CC = timingSampleFrame;
  D_800C8060 = timingSampleAppend;
  D_800C8058 = timingRingPush;
  *((u64 *) (((char *) new_var) + 8)) = ret;
  D_8009BB14 = a2;
  D_8009BB18 = a3;
  D_8009BB1C = t0;
  gTimingHook = t1;
}
