#include "common.h"

extern u8 gOrderState;
extern u16 gOrderEntryCount;
extern u8 *gEventRecs;

/* Walks the order entries (count in gOrderEntryCount, 0x2C4 bytes apart, starting at the entry
 * base +0x10): clears flag bit 1 on each, sets it again when the matching gOrderState
 * halfword is nonzero, and returns how many were set. */
/* Walks gOrderEntryCount order entries (0x2C4 bytes apart, starting at the entry base +0x10): clears flag bit 1 on each, sets it again when the matching gOrderState halfword is nonzero, and returns how many were set. */ s32 orderRefreshEntryFlags(void)
{
  u16 *countPtr;
  s32 pad;
  u32 index;
  s32 setCount;
  u8 *recsPtr;
  u8 *recsBase;
  u8 *entry;
  u8 *stateFlag;
  u16 entryCount;
  (void) (&pad);
  index = 0;
  entryCount = gOrderEntryCount;
  recsPtr = (u8 *) (&gEventRecs);
  recsBase = *((u8 **) recsPtr);
  setCount = 0;
  if (entryCount)
  {
    countPtr = (u16 *) (recsPtr - 0x20);
    stateFlag = (&gOrderState) + 0x7DB0;
    entry = recsBase + 0x10;
    do
    {
      u16 flagWord = (*((u16 *) entry)) & 0xFFFD;
      *((u16 *) entry) = flagWord;
      if (*((u16 *) (stateFlag + 0x10)))
      {
        *((u16 *) entry) = flagWord | 2;
        setCount++;
      }
      entry += 0x2C4;
      index++;
      stateFlag += 2;
    }
    while (index < (*countPtr));
  }
  return setCount;
}
