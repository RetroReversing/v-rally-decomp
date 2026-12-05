#include "common.h"

extern unsigned char D_800B6819;
extern int gLeague;
extern void *gRecords;
s32 selectAddTextList();
void *selectGetEntry(u32);
void select_propagate_values(s32, u32, u32);
s32 hud_setup_stage_results();
#ifdef PORT
void loadRoomTexturePacks(void *, char *);
#else
void loadRoomTexturePacks(void *, s32);
#endif
s32 stream_state_update();
s32 recordSetByte9();
s32 setRecordSlotValue();
s32 league_set_hook_entry();
extern s8 gScriptCmdFlagMask;
extern s8 D_800A14D6;
extern s8 D_800A14D7;
extern s8 D_800A14D8;
extern u8 gStreamPhase;
extern char gOrderState[];
extern char stream_state[];
extern s32 stage_stub_return_true;
void menuUpdateFrame();
static inline u16 *inline_fn()
{
  return (u16 *) (gRecords + 0x1E);
}

/* Scans the order-state table for a nonzero entry, updates the league/select hooks
 * for that result, then advances the stored stage records when the stream is still
 * in phase 0. */
void updateStageRecordSelection(void)
{
  s32 pad[2];
  char *orderPtr;
  char *rec;
#ifdef PORT
  char *slotBase;
#else
  s32 slotBase;
#endif
  s32 hitFlag;
  s32 scanStart;
  s32 scanCount;
  s32 hit;
  s32 scanBase;
  int slotIdx;
  u16 phaseVal;
  u16 phaseKey;
  u16 savedStageE;
  int isPhase0;
  char *slotPtr;
  u32 scanLimit;
  u32 scanI;
  u8 savedFlag21;
  void *recordsPtr;
  void *recordsPtr7;
  u8 savedFlag23;
  void *entry;
  u16 *stageFlagPtr;
  hit = 0;
  if (D_800B6819 != 0)
  {
    scanCount = 4;
    scanStart = 8;
    goto scan;
    found:
    hit = 1;

    goto scanned;
  }
  else
  {
    scanCount = 8;
    scanStart = 0;
  }
  scan:
  scanLimit = scanCount & 0xFFFF;

  scanI = 0;
  if (scanLimit != 0)
  {
    scanBase = scanStart & 0xFFFF;
    orderPtr = ((char *) gOrderState) + 0x7DC0;
    do
    {
      if (((u16 *) orderPtr)[scanBase + scanI] != 0)
      {
        orderPtr += (s32) 0x7DC0;
        goto found;
      }
      scanI++;
    }
    while (scanI < scanLimit);
  }
  scanned:
  ;

  ;
  ;
  ;
  ;
  ;
  ;
  ;
  ;
  hitFlag = hit;
  ;
  slotIdx = 3;
  ;
  ;
  ;
  if (!(hitFlag & 0xff))
  {
    if (hit)
    {
      recordSetByte9((s32) gLeague, 0x28, 0);
      entry = selectGetEntry(slotIdx);
      ((s8 *) entry)[0xF] = 0x50;
      ((s8 *) entry)[0x10] = 0x50;
      ((s8 *) entry)[0x11] = 0x50;
    }
    else
    {
      recordSetByte9((s32) gLeague, 0x28, 0);
      entry = selectGetEntry(slotIdx);
      ((s8 *) entry)[0xF] = 0x50;
      ((s8 *) entry)[0x10] = 0x50;
      ((s8 *) entry)[0x11] = 0x50;
    }
  }
  else
  {
    recordSetByte9((s32) gLeague, 0x28, 1, hit);
  }
  slotPtr = (stream_state + 0x10386) + ((*((u16 *) (gRecords + 0x1E))) * 4);
  #ifdef PORT
  slotBase = *((char **) slotPtr);
#else
  slotBase = *((s32 *) slotPtr);
#endif
  recordsPtr = gRecords;
  rec = (char *) (((((u32) (*((u16 *) (gRecords + 0x20)))) * 0x2C4) + slotBase) + ((*((u16 *) (gRecords + 0x22))) << 6));
  *((u8 *) (gRecords + 0x2E)) = *((u8 *) (rec + 0x37));
  loadRoomTexturePacks(recordsPtr, slotBase);
  setRecordSlotValue((s32) gLeague, 4, 0x14);
  league_set_hook_entry((s32) gLeague, 4, 0x10000, (&stage_stub_return_true));
  stream_state_update();
  if ((*((u16 *) (gRecords + 0xE))) < 2U)
  {
    recordSetByte9((s32) gLeague, 0x27, 0);
    ((s8 *) selectGetEntry(2))[0x41] = 0;
    select_propagate_values(2, 1, 5);
  }
  hud_setup_stage_results();
  if (((s32) gStreamPhase) < slotIdx)
  {
    if (isPhase0 = gStreamPhase == 0)
    {
      if (gStreamPhase == 0)
      {
        gScriptCmdFlagMask = 4;
        savedStageE = *((u16 *) (gRecords + 0xE));
        ;
        savedFlag21 = *((u8 *) (gRecords + 0x21));
        savedFlag23 = *((u8 *) (gRecords + 0x23));
        recordsPtr7 = gRecords;
        *((u16 *) (gRecords + 0xE)) = 1U;
        if ((*((s32 *) (gRecords + 0x20))) == 0x20001)
        {
          *((u16 *) (gRecords + 0x20)) = 1U;
          *((u16 *) (gRecords + 0x22)) = 2U;
        }
        else
          if ((*((s32 *) (recordsPtr7 + 0x20))) == 0x40000)
        {
          stageFlagPtr = (u16 *) (gRecords + 0x20);
          *inline_fn() = 4U;
          *stageFlagPtr = 0U;
          *((u16 *) (gRecords + 0x22)) = 1U;
        }
        else
          if ((*((s32 *) (gRecords + 0x20))) == 0x50001)
        {
          *((u16 *) (gRecords + 0x20)) = 0xAU;
          *((u16 *) (gRecords + 0x22)) = 0U;
        }
        phaseKey = *((u16 *) (gRecords + 0x20));
        phaseVal = *((u16 *) (gRecords + 0x22));
        D_800A14D6 = (s8) (*((u16 *) (gRecords + 0x1E)));
        D_800A14D7 = (s8) phaseKey;
        D_800A14D8 = (s8) phaseVal;
        menuUpdateFrame();
        gScriptCmdFlagMask = 1;
        *((u16 *) (gRecords + 0x1E)) = 5U;
        *((u16 *) (gRecords + 0x20)) = (u16) savedFlag21;
        *((u16 *) (gRecords + 0x22)) = (u16) savedFlag23;
        *((u16 *) (gRecords + 0xE)) = savedStageE;
      }
    }
  }
  selectAddTextList(0x2A, 3, 0, 0);
}
