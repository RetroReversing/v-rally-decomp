#include "common.h"

typedef struct LayoutRecord { s32 a; u8 b; u8 pad[3]; s32 c; } LayoutRecord;
typedef struct Entry { void (*fn)(s32,s32,s32); LayoutRecord *data; u8 count,a,b,pad; } Entry;
typedef struct Inner { void (*fn)(void); LayoutRecord *data; Entry *subs; u8 count,start,cur,extra; s32 zero; } Inner;
typedef struct Root { u16 n; s16 a; u16 b,pad; s32 c,d; Inner *inner; u8 e; u8 padding[3]; } Root;
typedef struct G1468
{
  unsigned char pad0[0x1F8];
  s32 x1f8;
  s32 x1fc;
  s8 x200;
  unsigned char pad201[0x8b];
  void (*cb)(void);
} G1468;
typedef struct A5474
{
  s32 a;
  s32 b;
  s8 c;
} A5474;
extern Root *gLeague;
extern s32 gSelectStepMode;
extern void *gSelectStepHandle;
extern G1468 *gSelectState;
extern s32 D_800A14BC[];
extern A5474 sLeagueParamsLogoEden;
extern void resetOrderSlots(void);
extern void setSoundEntryTable(s32);
extern void *loadStringTable(s32);
extern void object_free_blocks(void *);
extern s32 select_reset_text_default();
extern void select_begin_reset(void);
extern void carStatePackRecord(void);
extern s32 saveRaceToPak(void);
extern void padInitRumblePak4(void);
extern void stub_noop_80084AF4(void);
extern s32 pad_port_disconnected(s32);
extern u8 countConnectedControllers(void);
extern s32 cont_port_is_connected(s32, s32);
extern void select_touch_first_entry(void);

/* Starts a league stage: picks the stage index from the inner table's cursor, reloads the
 * stage's resources, and, if every connected controller passes its check, sets up the
 * stage's records and enters the stage. Otherwise it only runs the common start and
 * installs the fallback callback. */
s32 leagueStartStage(s32 resetTextA, s32 resetTextB)
{
  s32 port;
  s32 idx;
  s32 allConnected;
  s32 portTotal;
  Inner *innerArr;
  u8 *stateBytes;
  Inner *inner;
  LayoutRecord *layoutRec;
  innerArr = gLeague->inner;
  gSelectStepMode = (innerArr[3].cur - innerArr[3].start) + 1;
  setSoundEntryTable(gSelectStepMode & 0xFF);
  allConnected = 1;
  carStatePackRecord();
  idx = 0;
  saveRaceToPak();
  object_free_blocks(gSelectStepHandle);
  gSelectStepHandle = loadStringTable(D_800A14BC[gSelectStepMode]);
  {
    u8 portCount = countConnectedControllers();
    if (portCount)
    {
      portTotal = portCount;
      do
      {
        port = idx & 0xFF;
        if (pad_port_disconnected(port))
        {
          allConnected &= -(cont_port_is_connected(port, 2) != 0);
        }
        idx++;
      }
      while (((u32) (idx & 0xFF)) < ((u32) portTotal));
    }
  }
  if (allConnected & 0xFF)
  {
    idx = 0;
    stub_noop_80084AF4();
    padInitRumblePak4();
    resetOrderSlots();
    inner = gLeague->inner;
    do
    {
      layoutRec = gLeague->inner[3].subs[idx & 0xFF].data;
      layoutRec[3].c = 5;
      idx++;
    }
    while (((u32) (idx & 0xFF)) < 3);
    stateBytes = ((u8 *) gSelectState) + 0x1F8;
    gLeague->inner[0].data[2].c = 5;
    __builtin_memcpy(&gSelectState->x1f8, &sLeagueParamsLogoEden, 9);
    select_reset_text_default(resetTextA, resetTextB);
    select_begin_reset();
  }
  else
  {
    select_reset_text_default(resetTextA, resetTextB);
    gSelectState->cb = select_touch_first_entry;
  }
  return 0;
}
