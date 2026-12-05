#include "common.h"

#define H(p,o) (*(s16 *)((u8*)(p)+(o)))
#define U(p,o) (*(u16 *)((u8*)(p)+(o)))
#define A(p,o) (*(u8 **)((u8*)(p)+(o)))
typedef struct Blob
{
  s32 words[177];
} Blob;
extern u8 *gSelectState;
extern u8 *gLeague;
extern u8 *gRecords;
extern u8 D_800A161C[];
extern u8 D_800A1620;
extern s32 D_800AFA58;
extern Blob *gRoomTable[];
extern void clearSelectSlots(void);
extern void loadMenuSlotTextures(void);
extern void updateSelectedMenuEntry(void);
extern void selectConfirmEntry(void);
extern void copyCurrentRecordFields(void *, s16);
extern void selectSetupEntry(s32, u16);
extern void recordSetByte9(void *, u16, s32);
extern void league_set_hook(void *, u16, s32, void *);
void *selectGetEntry(u32);
extern void loadStreamEntryTable(Blob);

/* Season setup for the league screen: resets the record and state blocks, sets
 * up the four league slots (mode 2 uses the second bank of slots), and installs
 * the per-slot callback. Then loads the track blob chosen in the state block. */
void league_season_setup(void)
{
  Blob blob;
  s32 i;
  s32 k;
  s32 val;
  s16 leagueMode;
  u8 *p;
  u8 *q;
  clearSelectSlots();
  loadMenuSlotTextures();
  {
    u8 *records = gRecords;
    u8 *state = gSelectState;
    U(records, 0x20) = 0;
    state[0x23c] = D_800A1620;
  }
  {
    u8 *league = gLeague;
    leagueMode = H(league, 2);
    if (leagueMode == 2)
    {
      A(league, 0x10)[(2 * 20) + 0xE] = gRecords[0x21] + 9;
    }
    else
    {
      u8 *entry = A(league, 0x10);
      entry[(leagueMode * 20) + 0xE] = 4 + gRecords[0x21];
      copyCurrentRecordFields(entry, leagueMode);
    }
  }
  i = 0;
  val = 80;
  D_800AFA58 = U(gRecords, 0x20);
  do
  {
    if (H(gLeague, 2) == 2)
    {
      selectSetupEntry(i + 9, U(gRoomTable[D_800A161C[i + 4]], 0x14));
    }
    else
    {
      selectSetupEntry(i + 4, U(gRoomTable[D_800A161C[i + 4]], 0x14));
    }
    if ((i != 0) && ((U(gRecords, 0x2a) & (0x1000 << (i - 1))) != (0x1000 << (i - 1))))
    {
      recordSetByte9(gLeague, i + 9, 0);
      recordSetByte9(gLeague, i + 4, 0);
      p = selectGetEntry(i);
      if (i != 3)
      {
        p[0xf] = 80;
        p[0x10] = 80;
        p[0x11] = 80;
      }
      else
      {
        k = 3;
        q = p + 6;
        do
        {
          q[0x41] = 0;
          q -= 2;
        }
        while ((--k) >= 0);
      }
    }
    league_set_hook(gLeague, (H(gLeague, 2) == 2) ? (i + 9) : (i + 4), 16, selectConfirmEntry);
    i++;
  }
  while (i < 4);
  if (H(gLeague, 2) == 1)
  {
    *((void **) (gSelectState + 0x28c)) = updateSelectedMenuEntry;
  }
  blob = *gRoomTable[gSelectState[0x23c]];
  loadStreamEntryTable(blob);
}
