#include "common.h"

extern s32 gOrderState;
extern char *gEventRecs;
extern u16 gOrderEntryCount;

/* For each order event record (0x2C4 bytes, from gEventRecs, gOrderEntryCount records),
 * sets its flag in gOrderState's flag table (+0x7DB0, entry 8+i) to 1 when record flag 0x2
 * is set, else 0. */
void updateOrderEntryFlags(void)
{
  volatile char pad[8];
  u32 i;
  u16 bit;
  char **recsPtr;
  char *rec;
  s16 *flags;
  u16 *count;

  recsPtr = &gEventRecs;
  rec = *recsPtr;
  i = 0;
  if (gOrderEntryCount != 0)
  {
    bit = 1;
    do { count = (u16 *) (((char *) recsPtr) - 0x20); } while (0);
    flags = (s16 *) (((char *) (&gOrderState)) + 0x7DB0);
    do
    {
      flags[i + 8] = 0;
      if ((*((u16 *) (rec + 0x10))) & 2)
      {
        flags[i + 8] = bit;
      }
      rec += 0x2C4;
      i++;
    }
    while (i < (*count));
  }
}
