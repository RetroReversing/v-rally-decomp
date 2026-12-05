#include "common.h"

/* Ticks down the countdown in arg0[1] (a value of 1 wraps to 2, which is kept as-is) for a
 * record whose state arg0[0] is not 2 and whose flag arg0[3] is clear. If arg1 is active
 * (arg1[3] set), its countdown arg1[1] is subtracted too. Returns 1 when the countdown has
 * run out or the state is 4, otherwise 0. */
/* Ticks down a path node's countdown (pathNode[1]), also subtracting the parent's countdown while it is active; returns 1 when the countdown runs out or the state is 4. */ s32 pathCountdownTick(u16 *pathNode, u16 *parentNode)
{
  s32 countdown;
  s32 expired;

  countdown = pathNode[1];
  expired = 0;
  if (pathNode[3] == 0 && pathNode[0] != 2)
  {
    if (countdown == 1)
    {
      countdown = 2;
    }
    else
    {
      countdown -= 1;
    }
    if (parentNode[3] != 0)
    {
      countdown -= parentNode[1];
    }
  }
  if (countdown == 0 || pathNode[0] == 4)
  {
    expired = 1;
  }
  return expired;
}
