#include "common.h"

typedef struct 
{
  s32 w[177];
} Block635;
extern u8 stream_state[];
extern u8 gOrderState[];
extern u8 *gSelectState;
extern u16 gRoomCount;
extern Block635 *gRoomTable;
void clearSelectSlots(void);
void loadMenuSlotTextures(void);
void hudRebuildSlotTable(void);
void selectSetupEntry(s32, s32);
void list_set_flag2_at_index(s32);
void text_obj_set_disabled(u32);
void loadStreamEntryTable(Block635);

/* Resets the race HUD: clears the event's position fields, primes the per-slot
 * entries for the current event's record count, then refreshes the slot table
 * and the row pointer used by the HUD. */
void InitRaceHud(void)
{
  Block635 slots;
  s32 i;
  s32 j;
  u8 *mgr;
  u8 *event;
  int new_var;
  short new_var2;
  u8 *row;
  clearSelectSlots();
  loadMenuSlotTextures();
  hudRebuildSlotTable();
  event = *((u8 **) (stream_state + 0x32F2));
  mgr = *((u8 **) (stream_state + 0x325A));
  *((s16 *) (event + 0x20)) = 0;
  *((s16 *) (event + 0x22)) = 0;
  new_var = (new_var2 = 0);
  if ((*((s16 *) (mgr + 2))) == 1)
  {
    i = new_var2;
    if (gRoomCount > new_var2)
    {
      j = new_var2;
      do
      {
#ifdef PORT
        selectSetupEntry(i + 6, *((u16 *) (((u8 *) gRoomTable) + j + 0x14)));
#else
        selectSetupEntry(i + 6, *((u16 *) ((j + (int)gRoomTable) + 0x14)));
#endif
        i += 1;
        j += 0x2C4;
      }
      while (i < gRoomCount);
    }
    list_set_flag2_at_index(0);
    text_obj_set_disabled(19);
    text_obj_set_disabled(20);
    text_obj_set_disabled(21);
    text_obj_set_disabled(22);
  }
  else
  {
    i = new_var2;
    if (gRoomCount > new_var)
    {
      j = 0;
      do
      {
#ifdef PORT
        selectSetupEntry(i + 15, *((u16 *) (((u8 *) gRoomTable) + j + 0x14)));
#else
        selectSetupEntry(i + 15, *((u16 *) ((j + (int)gRoomTable) + 0x14)));
#endif
        i += 1;
        j += 0x2C4;
      }
      while (i < gRoomCount);
    }
  }
  slots = *gRoomTable;
  loadStreamEntryTable(slots);
  row = (*((u8 **) ((*((u8 **) (stream_state + 0x325A))) + 16))) + ((*((s16 *) ((*((u8 **) (stream_state + 0x325A))) + 2))) * 20);
  row[14] = row[13] + gSelectState[0x23B];
  *((s32 *) (gOrderState + 0x5550)) = 0;
}
