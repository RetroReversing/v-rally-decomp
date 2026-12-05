#include "common.h"

s32 order_table_swap(s32, s32);
s32 strncmp(s32, s32 *, s32);
extern char order_tag[];
extern s32 gOrderState;

/* Moves the entries whose name starts with order_tag (5 bytes) to the front of the order
 * table, keeping their order. Walks count entries of 0x14 bytes; the entry array pointer
 * lives at gOrderState+0x237C. */
/* Moves order-table entries whose name starts with order_tag to the front of the table, keeping their relative order. */ void orderMoveTaggedEntriesFront(s32 entryCount)
{
  s32 index;
  s32 matchCount;
  s32 entryOffset;
  s32 destIndex;

  matchCount = 0;
  index = 0;
  destIndex = 0;
  if (entryCount > destIndex)
  {
    entryOffset = 0;
    do
    {
      if (strncmp((*((s32 *) (((char *) (&gOrderState)) + 0x237C))) + entryOffset, (s32 *)order_tag, 5) == 0)
      {
        destIndex = matchCount & 0xFFFF;
        matchCount += 1;
        order_table_swap(index & 0xFFFF, destIndex);
      }
      index += 1;
      entryOffset += 0x14;
    }
    while (index < entryCount);
  }
}
