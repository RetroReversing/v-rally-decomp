#include "common.h"

#ifdef PORT
extern u8 *gControllerInputContext;
#else
extern s32 gControllerInputContext;
#endif

/* For mode 2 only: if the request state word of the slot's object (pointer stored at
   gControllerInputContext + slotIndex * 4 + 0x38C) is 1, clears its completion word,
   stores completeValue in its byte at 0x14, and returns 1. Otherwise returns 0. */
s32 controllerSlotCompleteRequest(u8 slotIndex, u8 requestMode, u8 completeValue)
{
  s32 *slotState;
#ifdef PORT
  u8 *slotEntry;
#else
  s32 slotEntry;
#endif

  if (requestMode != 2)
  {
    return 0;
  }
#ifdef PORT
  slotEntry = gControllerInputContext + (slotIndex * 4);
#else
  slotEntry = (slotIndex * 4) + gControllerInputContext;
#endif
  slotState = *(s32 **)(slotEntry + 0x38C);
  if (slotState[1] != 1)
  {
    return 0;
  }
  slotState[2] = 0;
  *(u8 *)((char *)*(s32 **)(slotEntry + 0x38C) + 0x14) = completeValue;
  return 1;
}
