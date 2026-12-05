#include "common.h"

typedef struct { u8 a; u8 b; u8 c; u8 d; u8 e; } Rating;
typedef struct { u8 data[40]; } Unit;
typedef struct { u8 pad[0x44]; Unit units[4]; } Game;
typedef struct { u8 pad[6]; u8 active; u8 rest[57]; } Entry;
extern Rating gDriverScores[];
extern Game *gRecords;
extern Entry D_800C3756[];
s32 strCmp(void *, void *);

/* For each active entry (the first 12), finds the matching unit slot in the current
   game and adds points to that slot's rating and to the total in slot 4. Entries 0-7
   score in field c, the rest in field d. */
/* For each active entry (the first 12), finds its unit slot in the current game and adds points to that slot's rating and the total in slot 4. Entries 0-7 score in field c, the rest in field d. */ void scoreActiveEntries(void)
{
  u8 entry;
  u8 slot;
  for (entry = 0; entry < 12; entry++)
  {
    if (D_800C3756[entry].active == 1)
    {
      slot = 0;
      while (strCmp(&gRecords->units[slot], &D_800C3756[entry]) != 0 && slot < 4)
      {
        slot++;
      }
      if (entry < 8)
      {
        gDriverScores[slot].c += 9;
        gDriverScores[4].c += 9;
      }
      else
      {
        gDriverScores[slot].d += 7;
        gDriverScores[4].d += 7;
      }
    }
  }
}
