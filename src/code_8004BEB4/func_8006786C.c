#include "common.h"

typedef struct
{
  u8 pad0[0x228];
  u8 unk228;
  u8 pad229[2];
  s8 unk22B;
  u8 pad22C[0x19];
  u8 unk245;
  u8 pad246[7];
  u8 unk24D;
  u8 pad24E[0x35];
  u8 unk283;
  u8 pad284[4];
  void (*unk288)(void);
  void (*unk28C)(void);
} Obj;
extern Obj *gSelectState;
extern u8 stream_state[];
extern volatile unsigned short glyph_record_reset(u8);
extern void unpackRecord(u8);
extern void recordGlyphPack(u8, void *);
extern void saveRaceToPak(void);
extern void selectResetText(s32, s32, s32, s32);
extern void select_init_screen(void);
extern void drawCurrentSelectEntry(void);

/* Opens the select screen's record slot: copies the three bytes of the current state into
 * the slot table entry for the chosen car, finds or claims a record slot for it, then
 * resets the input flags and installs the screen's update and draw callbacks. */
/* Opens the select screen for the chosen car: saves its three record bytes into the slot table, finds or claims a record slot for the car, resets the screen text, and installs the screen's update and draw callbacks. */ s32 selectOpenRecordSlot(void)
{
  u8 *slotBytes;
  u8 *records;
  u8 *slotEntry;
  Obj *selectState;
  Obj *screen;
  u8 *recordsAlias;
  Obj *screenCopy;
  Obj *stateA;
  Obj *stateB;
  s8 carId;
  s32 carIndex;
  s32 recCar;
  u8 i;
  u8 found;
  u8 savedSlot;
  s32 slotOffset;
  s8 slotIndex;
  s32 result;
  volatile char framePad[8];
  glyph_record_reset(gSelectState->unk228);
  unpackRecord(gSelectState->unk228);
  carId = *((s8 *) (((u8 *) gSelectState) + 0x228));
  i = 0;
  slotOffset = ((carId * 5) * 8) + 0x44;
  slotBytes = (*((u8 **) (stream_state + 0x32F2))) + slotOffset;
  copy_loop:
  selectState = gSelectState;

  found = i & 0xFF;
  slotBytes[found] = *((u8 *) ((((u8 *) selectState) + found) + 0x283));
  i++;
  if ((i & 0xFF) < 3)
  {
    goto copy_loop;
  }
  slotBytes[3] = 0;
  recordGlyphPack(gSelectState->unk228, slotBytes);
  saveRaceToPak();
  { extern u8 * volatile gRecords; records = gRecords; }
  screen = gSelectState;
  slotBytes = records;
  recordsAlias = slotBytes;
  i = 1;
  slotIndex = *((s8 *) (((u8 *) screen) + 0x22B));
  screenCopy = screen;
  carIndex = *((s8 *) (((u8 *) screen) + 0x228));
  savedSlot = *((u8 *) ((slotBytes + slotIndex) + 0x32));
  recCar = carIndex;
  found = i & 0xFF;
  search_loop:
  if ((*((u8 *) ((slotBytes + (i & 0xFF)) + 0x32))) == carIndex)
  {
    found = i & 0xFF;
    goto search_done;
  }

  i++;
  if ((i & 0xFF) < 4)
  {
    goto search_loop;
  }
  found = i & 0xFF;
  do
  {
    search_done:
    i = 0;

    if (found != 4)
    {
      slotIndex = *((s8 *) (((u8 *) screenCopy) + 0x22B));
      *((u8 *) ((slotBytes + slotIndex) + 0x32)) = (u8) recCar;
      slotEntry = *((u8 **) (stream_state + 0x32F2));
      slotEntry += found;
      slotEntry[0x32] = savedSlot;
    }
    selectResetText(i, 0, carIndex, recCar);
    {
      Obj *screenA;
      Obj *screenB;
      screenA = gSelectState;
      screenA->unk245 = 0;
      screenB = gSelectState;
      result = 0;
      screenA->unk288 = select_init_screen;
      screenA->unk28C = drawCurrentSelectEntry;
      screenB->unk24D = 0;
      return result;
    }
  }
  while (0);
}
