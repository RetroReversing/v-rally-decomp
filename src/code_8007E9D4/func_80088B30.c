#include "common.h"

/* Advances a byte-command stream by 0x100 in 8.8 fixed point per call until count reaches
 * limit. When the wait timer runs out, reads the next command byte(s) from the stream
 * pointer: a set high bit stores the value and reloads the timer, otherwise the timer
 * is reloaded from the following byte(s). */
typedef struct {u8 p0[8];u32 limit;u8 p1[4];u32 count;u8 p2[0x20];u8 * volatile ptr;u8 p3[0x62];u16 timer;u8 p4[0x18];s8 b4;} S88B30;
void cmdStreamStep(S88B30 *stream)
{
  S88B30 *base = stream;
  u16 one = 1, timerLeft;
  u8 *cmdPtr;
  u8 *extPtr;
  u8 *lenPtr;
  u8 cmd;
  s32 waitHigh;
  do {
    base->count += 0x100;
    timerLeft = base->timer - 1;
    base->timer = timerLeft;
    if (timerLeft == 0) {
      cmdPtr = base->ptr;
      base->ptr = cmdPtr + 1;
      cmd = *cmdPtr;
      if (cmd >= 0x80) {
        extPtr = base->ptr;
        base->b4 = cmd & 0x7f;
        base->ptr = extPtr + 1;
        cmd = *extPtr;
        if (cmd >= 0x80) {
          lenPtr = base->ptr;
          waitHigh = (cmd & 0x7f) << 8;
          base->timer = waitHigh;
          base->ptr = lenPtr + 1;
          base->timer = *lenPtr + (waitHigh + 2);
        } else {
          base->timer = cmd + 2;
        }
      } else {
        base->b4 = cmd;
        base->timer = one;
      }
    }
  } while (base->count < base->limit);
}
