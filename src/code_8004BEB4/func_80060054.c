#include "common.h"

s32 slotSetSelected();
s32 stream_refresh_car_flags();
extern char stream_state[];

/* Claims the first clear bit (0..3) in the flag byte at +0x2F of the current stream slot
 * and sets it. Then refreshes the car flags and selects the slot index. Always returns 0. */
s32 slotClaimFlagBit(void)
{
  s32 slotIndex;
  s32 bitShift;
  s32 bitValue;
  u8 flags;
  short one;
  void *slot;

  slotIndex = 0;
  one = 1;
  loop_1:
  slot = *((void **) (stream_state + 0x32F2));
  flags = *((u8 *) (((char *) slot) + 0x2F));
  bitShift = slotIndex & 0xFF;
  bitValue = (bitValue = (s32) flags) >> bitShift;
  bitValue &= 1;
  slotIndex += 1;
  if (bitValue == 0)
  {
    do
    {
      bitValue = one << bitShift;
    }
    while (0);
    bitValue |= flags;
    *((u8 *) (((char *) slot) + 0x2F)) = (u8) bitValue;
  }
  else
  {
    bitValue = slotIndex & 0xFF;
    bitValue = ((u32) bitValue) < 4U;
    if (bitValue != 0)
    {
      goto loop_1;
    }
  }
  stream_refresh_car_flags(flags, slot, one);
  slot = (void *) (slotIndex & 0xFF);
  slotSetSelected(0x1C, slot);
  bitValue = 0;
  return 0;
}
