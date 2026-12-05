#include "common.h"

extern int gTextLines;
s32 order_table_swap();
s32 strncmp();
extern char gTagBrd[];
extern char gTagCtr[];
extern char gOrderState[];

/* For each of the `count` text lines (0x14 bytes apart, from gTextLines) whose 4-byte tag is gTagBrd or
 * gTagCtr, moves it to the front of the order table with order_table_swap. */
void orderTaggedTextLinesFirst(s32 count)
{
  char pad[8];
  s32 temp_a1;
  s32 lineIdx;
  s32 lineOff;
  s32 taggedCount;
  taggedCount = 0;
  lineIdx = 0;
  if (count > 0)
  {
    lineOff = 0;
    do
    {
      if ((strncmp(gTextLines + lineOff, &gTagBrd, 4) == 0) || (strncmp(gTextLines + lineOff, &gTagCtr, 4) == 0))
      {
        temp_a1 = taggedCount & 0xFFFF;
        taggedCount += 1;
 do { order_table_swap(lineIdx & 0xFFFF, temp_a1); } while (0);
      }
      lineIdx += 1;
      lineOff += 0x14;
    }
    while (lineIdx < count);
  }
}
