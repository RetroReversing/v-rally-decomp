#include "common.h"

#define sp18 buf.h
#define sp1A buf.c
typedef struct 
{
  u8 p[6];
  s16 x;
  u16 y;
  u8 pad;
  u8 q;
  u8 r;
  u8 g;
  u8 b;
  u8 a;
} Sp;
typedef struct 
{
  u8 p[0x20];
  u16 a;
  u16 b;
} Sel;
extern u8 *gRoomTable;
extern Sel *gRecords;
s32 formatRaceTime(u16, void *);void *textObjGet(u32);
s32 group_set_color(void *, s32, s32, s32, s32);
void draw_palette_sprite(void *, s16, s16, void *);
s32 memset(void *, s32, s32);
s32 appendString(void *, void *);
s32 format_to_buffer(void *, void *, s32, void *);
extern char D_800A5684[];
extern s16 D_800A568C;
extern s8 D_800A568E;
extern char D_800A5690[];
static inline s32 *recordValuePtr(u8 *base, unsigned char rowIdx, int shift)
{
  return (s32 *) ((base + ((rowIdx * 0x10) + (gRecords->b << shift))) + 0x2C);
}

/* Draws the three-row label block and then the value column of the record table:
 * each value is shown relative to the first row, with the first row's value shown
 * as is. Rows are 0x16 apart. */
void drawRecordTimeTable(void)
{
  struct 
  {
    s16 h;
    s8 c;
    s8 pad[13];
  } buf;
  s32 first = 0;
  s16 *valueX;
  void *valueBuf;
  Sp *valueText;
  s32 *rowValue;
  Sp *labelText;
  unsigned char row;
  s32 val;
  s32 n;
  labelText = textObjGet(0x10);
  memset(&sp18, 0, 0xF);
  n = 0;
  do
  {
    row = n & 0xFF;
    format_to_buffer(&sp18, D_800A5684, row + 1, (((gRoomTable + (gRecords->a * 0x2C4)) + ((gRecords->b << 6) + 0x2C)) + (row * 0x10)) + 6);
    n++;
    group_set_color(labelText, labelText->q, labelText->r, labelText->g, labelText->b);
    draw_palette_sprite((void *)(labelText), (s16)(labelText->x), (s16)(labelText->y + (row * 0x16)), (void *)(&sp18));
  }
  while (3U > ((u32) (n & 0xFF)));
  labelText = textObjGet(0x12);
  valueText = textObjGet(0x11);
  n = 0;
  valueBuf = &buf;
  do
  {
    row = n & 0xFF;
    rowValue = recordValuePtr(gRoomTable + (177 * (gRecords->a * 4)), row, 6);
    valueX = &valueText->x;
    val = *rowValue;
    memset(&sp18, 0, 0xF);
    formatRaceTime(val, &sp18);
    draw_palette_sprite((void *)(labelText), (s16)(labelText->x), (s16)(labelText->y + (row * 0x16)), (void *)(&sp18));
    if (row == 0)
    {
      first = val;
    }
    else
    {
      memset(&sp18, 0, 0xF);
      {
        s32 t1 = D_800A568C;
        s32 t2 = D_800A568E;
        sp18 = t1;
        sp1A = t2;
      }
      if (labelText)
      {
        formatRaceTime(val - first, &sp1A);
        appendString(valueBuf, D_800A5690);
        draw_palette_sprite((void *)(valueText), (s16)(*valueX), (s16)(valueText->y + (((row) - 1) * 0x16)), (void *)(valueBuf));
      }
      else
      {
        formatRaceTime(val - first, &sp1A);
        appendString(valueBuf, D_800A5690);
        draw_palette_sprite((void *)(valueText), (s16)(*valueX), (s16)(valueText->y + ((((unsigned int) row) - 1) * 0x16)), (void *)(valueBuf));
      }
    }
    n++;
  }
  while (((u32) (n & 0xFF)) < 3U);
}
