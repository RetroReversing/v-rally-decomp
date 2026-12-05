#include "common.h"

s32 osRecvMesg();
extern char gOrderState[];

/* Blocks until a message arrives on the 0x5C-byte queue record at (arg0 + arg1) in gOrderState, then returns its value (0 if none). */
/* Blocks until a message arrives on the order queue record at (bank + index) in gOrderState, then returns its value (0 if none). */ s32 orderWaitMessage(s32 bank, s32 index)
{
  int value;
  s32 *mesg;
  int result;
  result = 0;
  osRecvMesg(((bank + index) * 0x5C) + (gOrderState + 0x5924), &mesg, 1);
  if (mesg == NULL)
  {
    if (bank)
    {
      return result;
    }
    else
    {
      return result;
    }
  }
  value = *mesg;
  return value;
}
