#include "common.h"

s32 flag_test_bit0();
s32 stream_run_entry_callbacks();
extern s32 gPadFlags;
extern char gOrderState[];
extern char stream_state[];

/* When pad flag bit 2 is clear and the order-state check at +0x7320 passes, passes the
 * first word at stream_state+0x7162 to stream_run_entry_callbacks. */
/* When pad flag bit 2 is clear and the order-state check passes, runs the first stream entry callback at stream_state+0x7162. */ void runStreamEntryIfReady(void)
{
  s32 *entryPtr;
  s32 runs;
  s32 entryWord;

  if (!(gPadFlags & 2))
  {
    if (flag_test_bit0(gOrderState + 0x7320) != 0)
    {
      runs = 0;
      entryPtr = (s32 *) (stream_state + 0x7162);
      do
      {
        entryWord = *entryPtr;
        entryPtr++;
        stream_run_entry_callbacks(entryWord);
        runs++;
      }
      while (runs == 0);
    }
  }
}
