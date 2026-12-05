#include "common.h"

/* Derives the two 0x32-based offsets stored at +0x15 and +0x16 of the state block (obj+0x78) from the
 * u16 values at +4 and +6 divided by 40, then copies bytes between +0x14, +0x15, +0x16 and +0x17 depending
 * on whether the lo byte (+0xE) is below the hi byte (+0xF). */
/* Derives two offsets (+0x15 and +0x16) in the car state block from the u16 values at +4 and +6 divided by 40, then copies bytes between the state's +0x14..+0x17 fields depending on whether the lo byte is below the hi byte. */ void carUpdateStateOffsets(u8 *obj)
{
  u8 *carState = *((u8 **) (obj + 0x78));
  u8 *carStateAgain;
  s32 copyByte;
  s32 loBelowHi;
  s8 *dstByte;
  s32 loByte;
  s32 hiByte;
  u8 *stateTail;
  *((s8 *) (carState + 0x15)) = 0x32 - (((s16) (*((u16 *) (carState + 4)))) / 40);
  loByte = carState[0xE];
  hiByte = carState[0xF];
  loBelowHi = loByte < hiByte;
  carStateAgain = *((u8 **) (obj + 0x78));
  *((s8 *) (carStateAgain + 0x16)) = 0x32 + (((s16) (*((u16 *) (carStateAgain + 6)))) / 40);
  if (loBelowHi)
  {
    if (hiByte || obj)
    {
      *((s8 *) ((*((u8 **) (obj + 0x78))) + 0x14)) = (*((u8 **) (obj + 0x78)))[0x16];
      stateTail = *((u8 **) (obj + 0x78));
      copyByte = stateTail[0x15];
    }
    else
    {
      *((s8 *) ((*((u8 **) (obj + 0x78))) + 0x14)) = (*((u8 **) (obj + 0x78)))[0x16];
      stateTail = *((u8 **) (obj + 0x78));
      copyByte = stateTail[0x15];
    }
  }
  else
  {
    dstByte = (s8 *) ((*((u8 **) (obj + 0x78))) + 0x14);
    *dstByte = (*((u8 **) (obj + 0x78)))[0x15];
    stateTail = *((u8 **) (obj + 0x78));
    copyByte = stateTail[0x16];
  }
  stateTail[0x17] = copyByte;
}
