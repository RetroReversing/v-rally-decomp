#include "common.h"

#ifdef PORT
extern u8 *gOrderSlotTable;
#else
extern int gOrderSlotTable;
#endif

/* Spins a 16-step counter loop, then if gOrderSlotTable is set, copies four per-channel
 * s32 fields from each 0x130-byte channel record in channels into the table at +0x40..+0x4C. */
void copyChannelSlotFields(void *channels)
{
  s32 slot;
  u8 slotIdx;
  char *chan;
#ifdef PORT
#else
  s32 table;
#endif

  chan = channels;
  slot = 1;
  do
  {
    slot++;
  }
  while ((u32) (slot & 0xFF) < 0x11U);
  if (gOrderSlotTable != 0)
  {
    slot = 0;
    do
    {
#ifdef PORT
      slotIdx = slot & 0xFF;
      *((s8 *) (gOrderSlotTable + slotIdx + 0x40)) = *((s32 *) (chan + slotIdx * 0x130 + 0x90));
      *((s8 *) (gOrderSlotTable + slotIdx + 0x44)) = *((s32 *) (chan + slotIdx * 0x130 + 0xDC));
      *((s8 *) (gOrderSlotTable + slotIdx + 0x48)) = *((s32 *) (chan + slotIdx * 0x130 + 0x128));
      *((s8 *) (gOrderSlotTable + slotIdx + 0x4C)) = *((s32 *) (chan + slotIdx * 0x130 + 0x174));
#else
      table = gOrderSlotTable;
      slotIdx = slot & 0xFF;
      *((s8 *) (table + slotIdx + 0x40)) = *((s32 *) (chan + slotIdx * 0x130 + 0x90));
      *((s8 *) (gOrderSlotTable + slotIdx + 0x44)) = *((s32 *) (chan + slotIdx * 0x130 + 0xDC));
      *((s8 *) (gOrderSlotTable + slotIdx + 0x48)) = *((s32 *) (chan + slotIdx * 0x130 + 0x128));
      *((s8 *) (gOrderSlotTable + slotIdx + 0x4C)) = *((s32 *) (chan + slotIdx * 0x130 + 0x174));
#endif
      slot++;
    }
    while ((u32) (slot & 0xFF) < 4U);
  }
}
