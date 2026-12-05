#include "common.h"

extern signed char D_800AE865;
s32 func_8007F798();
extern volatile unsigned char gStreamInitDone;
extern char gOrderState[];
extern char stream_state[];

/* One-time setup: stores the two buffers in the stream state, clears their +0x14 flag byte
 * and sends message 6 to func_8007F798. Returns 1 on the first call, 0 after that. */
/* One-time setup: stores the two buffers in the stream state, clears their +0x14 flag byte and sends message 6 to func_8007F798. Returns 1 on the first call, 0 after that. */ /* One-time setup: stores the two buffers in the stream state, clears their +0x14 flag byte and sends message 6 to func_8007F798. Returns 1 on the first call, 0 after that. */ s32 streamInitBuffers(void *first, void *second)
{
  void **bufSlot;
  s32 ran;
  char *streamState;
  int one;
  ran = 0;
  if (gStreamInitDone == 0)
  {
    streamState = stream_state;
    D_800AE865 = 1;
    *((void **) (streamState + 0x1030A)) = first;
    *((void **) (stream_state + 0x3252)) = second;
    *((s8 *) (((char *) first) + 0x14)) = 0;
    bufSlot = (void **) (stream_state + 0x3252);
    *((s8 *) (((char *) (*bufSlot)) + 0x14)) = 0;
    gStreamInitDone = 1;
    func_8007F798(6, 0, *((void **) (stream_state + 0x1030A)));
    one = 1;
    ran = one;
  }
  return ran;
}
