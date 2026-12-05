#include "common.h"

extern void *gRecords;
extern char D_800B5B70;
extern unsigned char gLeaderFlag;
extern unsigned char D_800C7FA0;
extern int gPhysFrameCount;
extern short D_800B0D68;
extern short D_800C5CE8;
extern signed char D_800B0D6C;
extern signed char D_800C5CEC;
extern unsigned char D_800B6818;
s32 flag_test_bit0(void *);
void initRaceSession(void);
s32 objLoadSlotTables(void *, s32);
s32 obj_list_run_stages(void *);
s32 init_car_from_record(void *, void *, void *);
s32 updateStreamPlayFlags(void);
s32 race_entries_clear(s32 *);
short setupTrackBufferSlots(s32 *, s32);
extern s32 gRecordTimeScale;
extern s32 *gCarEntryTable;
extern s32 *gSlotTable;
extern u8 D_800A17F0;
extern char gOrderState[];
extern char stream_state[];

/* Per-frame record-screen update: loads the record state from gRecords, then either
 * runs the state-8 branch (refresh the displayed record entry), or sets up both record
 * tables and clears the new-record flags of the four entries. Anything else only
 * resets the table selector and reruns the table update. */
/* Per-frame record-screen update: loads the record state from gRecords, then either runs the state-8 branch (refresh the displayed record entry), or sets up both record tables and clears the new-record flags of the four entries. Anything else only resets the table selector and reruns the table update. */ void updateRecordScreen(void)
{
  s32 *entryTable;
  short temp_v0_2;
  char *new_var2;
  u8 slotIdx;
  int new_var;
  s32 var_v1;
  u16 temp_a0_2;
  u16 temp_v1;
  u8 entryFlags;
  void *var_s0;
  if (flag_test_bit0(gOrderState + 0x7320) == 0)
  {
    initRaceSession();
  }
  updateStreamPlayFlags();
  temp_v1 = *((u16 *) (gRecords + 0x1E));
  new_var2 = gOrderState;
  if (temp_v1 != 7)
  {
    if ((temp_v1 == 8) && (D_800A17F0 == 0))
    {
      if (gLeaderFlag != 0)
      {
        obj_list_run_stages(*((void ***) (gOrderState + 0x73F0)));
        var_s0 = *(*((void ***) (new_var2 + 0x73F0)));
        temp_v0_2 = (double) (*gCarEntryTable);
        if (D_800C7FA0 == 1)
        {
          var_s0 = *((void **) (((u8 *) var_s0) + 4));
        }
        objLoadSlotTables(var_s0, *gCarEntryTable);
        {
          void *p = *((void **) (((u8 *) var_s0) + 0x54));
          void *r = gRecords;
          ;
          *((s32 *) 0x800B6B00) = 5;
          *((s32 *) (((u8 *) p) + 0x50)) = 0;
          init_car_from_record(var_s0, r + (((*((u8 *) (r + 0x32))) * 0x28) + 0x44), r);
        }
      }
    }
    else
      if (flag_test_bit0((void *) (&D_800B5B70)) != 0)
    {
      entryTable = (s32 *) (gOrderState + 0x2408);
      gCarEntryTable = entryTable;
      gSlotTable = (s32 *) (stream_state + 0x592A);
      race_entries_clear(entryTable);
      race_entries_clear(gSlotTable);
      entryFlags = *((u8 *) (gRecords + 0xF));
      *((s16 *) (gOrderState + 0x2518)) = (s16) entryFlags;
      *((s16 *) (stream_state + 0x5A3A)) = (s16) entryFlags;
      temp_a0_2 = *((u16 *) (gRecords + 0x1E));
      if (temp_a0_2 == 0)
      {
        if ((*((u16 *) (gRecords + 0x1A))) != 0)
        {
          *((s8 *) (gOrderState + 0x251C)) = 0;
          *((s8 *) (stream_state + 0x5A3E)) = 0;
          setupTrackBufferSlots(gCarEntryTable, gRecordTimeScale * 0x1C2);
          setupTrackBufferSlots(gSlotTable, gRecordTimeScale * 0x1C2);
          slotIdx = 0;
          do
          {
            if (D_800C7FA0)
            {
              temp_v0_2 = slotIdx * 0x44;
              *((u16 *) ((gOrderState + 0x2410) + temp_v0_2)) |= 0x100;
              *((u16 *) ((stream_state + 0x5932) + temp_v0_2)) |= 0x100;
              slotIdx++;
            }
            else
            {
              temp_v0_2 = slotIdx * 0x44;
              *((u16 *) ((gOrderState + 0x2410) + temp_v0_2)) |= 0x100;
              *((u16 *) ((stream_state + 0x5932) + temp_v0_2)) |= 0x100;
              slotIdx++;
            }
          }
          while (slotIdx < 4);
          return;
        }
        goto block_18;
      }
      if ((temp_a0_2 == 5) && ((*((u8 *) (gOrderState + 0x7FC8))) == 0))
      {
        updateStreamPlayFlags();
      }
      block_18:
      *((s8 *) (gOrderState + 0x251C)) = 0;

      setupTrackBufferSlots(gCarEntryTable, gRecordTimeScale * 0x1C2);
    }
  }
}
