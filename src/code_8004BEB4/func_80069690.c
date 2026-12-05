#include "common.h"

extern u8 *gRecords;
void *selectGetEntry(u32);
s32 group_set_color();
void draw_palette_sprite(void *, s16, s16, void *);
s32 select_draw_results_table();
extern void *gSelectState;
extern char stream_state[];

/* Draws the current select entry: takes its colour from the entry's sub-record
   (or uses the fixed highlight colour when the entry's flag at +0x42 is set), then
   positions it from the sub-record and calls the follow-up update for the selected index. */
/* Draws the current select entry: takes its colour and position from the entry's sub-record, uses a fixed highlight colour when the entry's flag is set, then draws the results table for the selected index. */ void drawSelectEntry(void)
{
  int palRecOff;
  u8 red;
  u8 green;
  u8 blue;
  void *subRec;
  void *selEntry;

  selEntry = selectGetEntry(0);
  subRec = *((void **) (((char *) selEntry) + 0x28));
  red = 0xDC;
  if ((*((u8 *) (((char *) selEntry) + 0x42))) != 0)
  {
    green = 0xDC;
    blue = 0xE;
  }
  else
  {
    red = *((u8 *) (((char *) subRec) + 0xB));
    green = *((u8 *) (((char *) subRec) + 0xC));
    blue = *((u8 *) (((char *) subRec) + 0xD));
  }
  group_set_color(subRec, red, green, blue, 0xFF);
  draw_palette_sprite((void *)(subRec), (s16)(*((s16 *) (((char *) subRec) + 6))), (s16)(*((s16 *) (((char *) subRec) + 8))), (void *)(gRecords + (((*((s8 *) (((char *) gSelectState) + 0x22A))) * 0x28) + (palRecOff = 0x44))));
  select_draw_results_table(*((s8 *) (((char *) gSelectState) + 0x22A)));
}
