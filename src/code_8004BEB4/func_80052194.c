#include "common.h"

extern char gTextTagTable[];
extern char gOrderState[];
s32 order_table_swap();

/* Walks the first `entryCount` entries of the 0x14-byte table at gOrderState+0x237C. Each entry whose first
 * byte equals gTextTagTable's address has its order slots swapped by order_table_swap, numbered from 0. */
void textTableSwapTagEntries(s32 entryCount)
{
  char pad[8];
  s32 *entry_ptr;
  char (*base)[];
  s32 slot;
  s32 swapIndex;
  s32 entryIdx;
  s32 offset;
  s32 matchCount;
  s32 limit;
  u8 *entry;
  limit = entryCount;
  matchCount = 0;
  entryIdx = 0;
  if (limit > 0)
  {
    base = &gTextTagTable;
    entry_ptr = (s32 *)base;
    offset = 0;
    do
    {
      #ifdef PORT
      entry = *(u8 **)(gOrderState + 0x237C) + offset;
#else
      entry = (u8 *)(offset + *(u32 *)(gOrderState + 0x237C));
#endif
      #ifdef PORT
      if (*entry == (unsigned long)base)
#else
      if (*entry == (s32)base)
#endif
      {
        swapIndex = matchCount & 0xFFFF;
        matchCount += 1;
        slot = entryIdx & 0xFFFF;
        order_table_swap(slot, swapIndex);
      }
      entryIdx += 1;
      offset += 0x14;
    }
    while (entryIdx < limit);
  }
}
