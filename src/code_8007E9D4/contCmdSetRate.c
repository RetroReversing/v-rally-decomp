#include "common.h"

extern s32 gControllerInputContext;

/* Handles command 2 for controller channel `channel`. If the channel's state at +4 is 1, it
 * sets the +8 flag, stores 0xFF / divisor at +0xC (0xFF when divisor is 0), sets the +0x10
 * flag and returns 1. Returns 0 for other commands or when the state is not 1. */
s32 contCmdSetRate(s32 channel, s32 cmd, s32 divisor)
{
  s32 state;
  s32 result;
  void *channelCtx;
  void *chan;
  result = 0;
  if ((cmd & 0xFF) == 2)
  {
    channelCtx = ((channel & 0xFF) * 4) + gControllerInputContext;
    chan = *((void **) (((char *) channelCtx) + 0x38C));
    state = *((s32 *) (((char *) chan) + 4));
    if (state != 1)
    {
      return 0;
    }
    *((vs32 *) (((char *) chan) + 8)) = state;
    divisor = divisor & 0xFF;
    if (divisor != 0)
    {
      *((s32 *) (((char *) (*((void **) (((char *) channelCtx) + 0x38C)))) + 0xC)) = (s32) (0xFF / divisor);
    }
    else
    {
      *((s32 *) (((char *) (*((void **) (((char *) channelCtx) + 0x38C)))) + 0xC)) = 0xFF;
    }
    result = 1;
    *((s32 *) (((char *) (*((void **) (((char *) (((channel & 0xFF) * 4) + gControllerInputContext)) + 0x38C)))) + 0x10)) = 1;
    return result;
  }
  return result;
}
