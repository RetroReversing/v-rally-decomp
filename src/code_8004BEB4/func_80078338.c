#include "common.h"

extern u8 *gRecords;
extern u8 gOrderState[];

/* Returns the rank (0..3) of entry `slot` in the 4-entry time table of the
   current record row (gOrderState+0x7E08, 16 bytes per row). Rank 0 is the
   fastest time: each entry slower than slot lowers the rank by one. */
/* Returns the rank (0..3) of entry slot in the current row's 4-entry time table; rank 0 is the fastest time. */ u8 getTimeRank(u8 slot)
{
  u8 entry;
  u8 rank;
  u32 *times;

  rank = 4;
  times = (u32 *) (gOrderState + 0x7E08 + *(u16 *) (gRecords + 0x20) * 16);
  entry = 0;
  do {
    if (times[slot] < times[entry]) {
      rank--;
    }
    entry++;
  } while (entry < 4);
  return rank - 1;
}
