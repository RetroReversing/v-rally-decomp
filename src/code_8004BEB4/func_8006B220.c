#include "common.h"

s32 slotSetSelected();
s32 select_stream_char();
extern void *gSelectState;
extern void *gRecords;

/* Looks up the current select-screen entry in gRecords, picks a slot from its hash bytes,
 * and if the slot's value (+0x1C) is below 20 raises it by 10 and refreshes the display. */
/* Looks up the current select-screen record and slot; if the slot value is below 20, raises it by 10 and refreshes the display. */ s32 raiseSelectSlotValue(s32 arg0)
{
  s32 pad;
  char *slot;
  char *recordEntry;
  int valueOffset;
  char *recordBase;
  s16 slotValue;
  s16 raisedValue;
  recordBase = (char *) gRecords;
  recordEntry = recordBase + ((((u8 *) (recordBase + (*((s8 *) (((char *) gSelectState) + 0x228)))))[0x32] * 0x28) + 0x44);
  slot = recordEntry + ((select_stream_char(((u8 *) recordBase)[0x1F], ((u8 *) recordBase)[0x21], ((u8 *) recordBase)[0x23]) & ((long long) 0xFF)) * 2);
  slotValue = *((s16 *) (slot + 0x1C));
  valueOffset = 0x1C;
  raisedValue = slotValue;
  if (slotValue < 0x14)
  {
    raisedValue = slotValue + 0xA;
    *((s16 *) (slot + valueOffset)) = raisedValue;
    slotSetSelected(arg0, (-((s16) (raisedValue / 10))) + 2, slot);
  }
  return 1;
}
