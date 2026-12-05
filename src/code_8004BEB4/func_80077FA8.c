#include "common.h"

extern u8 *gRecords;
extern u8 gOrderState[];

/* Returns the ascending rank (0 = smallest first word, 3 = largest) of record
 * recordIndex within its group of four 32-byte records. The group starts at
 * gOrderState+0x6DAC plus the 16-bit offset stored at gRecords+0x1E. */
u8 getRecordRank(u8 recordIndex)
{
  u32 *rec;
  u32 *cmp;
  u8 i;
  u8 rank;
  u32 *groupBase;
  u32 *group;
  u32 t;
  u32 recordOffset;
  int one;

  rank = 4;
  recordOffset = recordIndex << 5;
  t = (u32) gRecords;
  t = *((u16 *) (t + 0x1E));
  groupBase = ((u32 *) (gOrderState + 0x6DAC)) + t;
  group = groupBase;
  rec = (u32 *) (((u8 *) group) + recordOffset);
  one = 1;
  i = 0;
  do
  {
    cmp = group + (i * 8);
    if ((*rec) < (*cmp))
    {
      rank--;
    }
    i++;
  }
  while (i < 4);
  return rank - one;
}
