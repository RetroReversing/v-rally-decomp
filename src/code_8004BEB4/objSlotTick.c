#include "common.h"

s32 obj_run_stages(void *);
s32 obj_reset_records(s32);
s32 activateStreamEntry();
s32 markOrderSlotIfStreamIdle(s32);
s32 objClearSubStatus(void *);
s32 updateStreamPlayFlags();
s32 car_slot_reset();
s32 initCarSlot(void *, void *, s32);
s32 slotResetEntryPair(s32);
s32 list_for_each(s32, s32 *);
s32 input_set_all_flags(s32);
extern s32 gPadFlags;
extern s8 D_800A1210;
extern void *gCarEntryTable;
extern s32 gSlotTable;
extern s32 gGameState;
extern s32 gOrderState;
extern s32 stream_state;
extern s32 objResetStreamNodes;

/* Runs one slot of the object table. A slot's chain (slot 1 also takes the
 * next entry) is ticked and drawn; if the slot is idle it is armed: its state
 * is set to 3, its flags are cleared, and its handlers are started. */
/* Runs one slot of the object table: ticks its chain (slot 1 also takes the next entry) and draws it; if the slot is idle it is armed with state 3, its flags are cleared and its handlers are started. */ void objSlotTick(s32 arg0)
{
  s32 slotIdx;
  char *slotFlags;
  s32 slotNum;
  void *slotBase;
  s32 slotNum2;
  s32 flagWord;
  char *streamStatePtr;
  union
  {
    u32 i;
    void *p;
  } state;
  void *slotEntry;
  void *cfg;
  slotBase = gCarEntryTable;
  slotNum2 = arg0 & 0xFF;
  state.p = *(*((void ***)(((char *)(&gOrderState)) + 0x73F0)));
  if (slotNum2 == 1)
  {
    state.p = *((void **)(((char *)state.p) + 4));
    if ((*((u16 *)(((char *)(*((void **)(((char *)(&stream_state)) + 0x32F2)))) + 0x1A))) == slotNum2)
    {
      state.p = *((void **)(((char *)state.p) + 4));
    }
  }
  if ((*((s32 *)(((char *)(*((void **)(((char *)state.p) + 0x6C)))) + 0x34))) != 0)
  {
    state.i = 0;
    loop_5:
    input_set_all_flags(state.i & 0xFF);

    state.i += 1;
    if (state.i < 4U)
    {
      goto loop_5;
    }
  }
  else
  {
    if (!((*((s32 *)(((char *)state.p) + 0x14))) & 0x80))
    {
      obj_run_stages(state.p);
    }
    obj_reset_records(*(*((s32 **)(((char *)state.p) + 0x38))));
    if ((*((s32 *)(((char *)(*((void **)(((char *)state.p) + 0x6C)))) + 0x34))) == 0)
    {
      *((s32 *)(((char *)state.p) + 0x14)) = (s32)((*((s32 *)(((char *)state.p) + 0x14))) & (~0x10));
    }
    if ((*((u16 *)(((char *)(*((void **)(((char *)(&stream_state)) + 0x32F2)))) + 0x1A))) == 1)
    {
      void *next = *((void **)(((char *)state.p) + 4));
      if (!((*((s32 *)(((char *)next) + 0x14))) & 0x80))
      {
        obj_run_stages(next);
      }
      obj_reset_records(*(*((s32 **)(((char *)next) + 0x38))));
      if ((*((s32 *)(((char *)(*((void **)(((char *)next) + 0x6C)))) + 0x34))) == 0)
      {
        *((s32 *)(((char *)next) + 0x14)) = (s32)((*((s32 *)(((char *)next) + 0x14))) & (~0x10));
      }
      state.p = *((void **)(((char *)next) + 0));
    }
    D_800A1210 = 0;
    updateStreamPlayFlags();
    if ((*((u8 *)(((char *)(&gGameState)) + 0x6C01))) != 0)
    {
      slotNum = arg0 & 0xFF;
      slotFlags = ((char *)(slotBase + (slotNum * 0x44))) + 8;
      if ((*((u16 *)slotFlags)) & 0x200)
      {
        initCarSlot(gCarEntryTable, state.p, slotNum);
        objClearSubStatus(state.p);
        slotResetEntryPair(slotNum);
        state.i = 0;
      }
      else
      {
        goto block_25;
      }
    }
    else
    {
      slotIdx = arg0 & 0xFF;
      slotEntry = slotBase + (slotIdx * 0x44);
      *((s16 *)(((char *)slotEntry) + 0xA)) = 3;
      streamStatePtr = (char *)(&stream_state);
      flagWord = *((u16 *)(((char *)slotEntry) + 8));
      cfg = *((void **)(streamStatePtr + 0x32F2));
      *((s16 *)(((char *)slotEntry) + 0xC)) = 0;
      flagWord &= 0xFDFF;
      *((u16 *)(((char *)slotEntry) + 8)) = (u16)flagWord;
      flagWord = -1;
      *((s32 *)(((char *)(*((void **)(((char *)state.p) + 0x44)))) + 0x28)) = flagWord;
      *((s32 *)(((char *)(*((void **)(((char *)state.p) + 0x70)))) + 0x28)) = flagWord;
      if ((*((u16 *)(((char *)cfg) + 0x1A))) == 1)
      {
        state.p = *((void **)(((char *)state.p) + 4));
        car_slot_reset(gSlotTable, (void **)state.p, slotIdx);
        state.p = *((void **)state.p);
      }
      if ((*((u16 *)(((char *)(*((void **)(streamStatePtr + 0x32F2)))) + 0xE))) == 1)
      {
        list_for_each(flagWord = *((s32 *)(((char *)(&gOrderState)) + 0x72FC)), &objResetStreamNodes);
      }
      *((s32 *)(((char *)state.p) + 0x14)) = (s32)((*((s32 *)(((char *)state.p) + 0x14))) | 0x10);
      block_25:
      state.i = 0;
    }
    do
    {
      input_set_all_flags(state.i & 0xFF);
      state.i += 1;
    }
    while (state.i < 4U);
    activateStreamEntry();
    if (gPadFlags & 0x4000)
    {
      markOrderSlotIfStreamIdle(arg0 & 0xFF);
    }
  }
}
