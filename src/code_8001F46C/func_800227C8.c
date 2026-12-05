#include "common.h"

s32 flag_test_bit0();
s32 flag_clear_bit0();
s32 heapReleaseBlock();
s32 list_for_each();
extern char gOrderState[];
extern char stream_state[];
extern s32 objRunHandlerList;

/* If the order-state block at +0x7320 is ready, hands each entry of the stream
 * table at +0x7162 to list_for_each with the shared callback, then releases the
 * entry through heapReleaseBlock, and finally calls flag_clear_bit0 on the block. */
/* If the order-state block at +0x7320 is ready, hands each entry of the stream table at +0x7162 to list_for_each with the shared handler, releases it through heapReleaseBlock, and clears the block's ready bit. */ void orderFlushStreamEntries(void)
{
  s32 *streamEntry;
  s32 entryValue;
  s32 passCount;

  if (flag_test_bit0(gOrderState + 0x7320) != 0)
  {
    passCount = 0;
    streamEntry = (s32 *) (stream_state + 0x7162);
    do
    {
      passCount += 1;
      list_for_each(*streamEntry, &objRunHandlerList);
      entryValue = *streamEntry;
      streamEntry += 1;
      heapReleaseBlock(entryValue);
    }
    while (passCount == 0);
    flag_clear_bit0(gOrderState + 0x7320);
  }
}
