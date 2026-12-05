#include "common.h"

extern unsigned char D_800B6819;
extern u8 *gRecords;void *textObjGet(u32);
s32 group_set_color();
void draw_palette_sprite(void *, s16, s16, void *);
s32 format_to_buffer();
extern u8 *gSelectState;
extern char D_800A5D30[];
extern char D_800A5D38[];
extern char D_800A5D40[];
extern char gOrderState[];
extern char stream_state[];
/* Draws the HUD readout rows: four rows of text, each with a label and a record value,
 * plus per-item entries when the record count is non-zero. */
/* Draws the HUD readout rows: four rows of text, each with a label and a record value, plus per-item entries when the record count is non-zero. */ void drawRecordHudRows(void)
{
  char textBuf[44];
  s32 recBase;
  u32 nItems;
  s32 hasItems;
  u8 *selFlags;
  s32 rowCount;
  s32 slotBase;
  s32 i;
  u8 itemIdx;
  u8 rowIdx;
  u32 itemCount;
  s32 rowCopy;
  u8 *rowFlagsPtr;
  u8 *recTbl;
  s32 recIdx;
  s32 recOfs;
  void *hdrObj;
  void *valObj;
  selFlags = (u8 *) (gSelectState + 0x24F);
  if (D_800B6819 != 0)
  {
    rowCount = 4;
    slotBase = 8;
  }
  else
  {
    rowCount = 8;
    slotBase = 0;
  }
  hdrObj = textObjGet(0);
  valObj = textObjGet(1);
  rowIdx = 0;
  itemCount = rowCount & 0xFF;
  nItems = itemCount;
  hasItems = itemCount != 0;
  recBase = slotBase & 0xFF;
  do
  {
    i = rowIdx;
    format_to_buffer(&textBuf, &D_800A5D30, *((u16 *) ((gOrderState + 0x7DB2) + (i * 4))));
    group_set_color(hdrObj, 0xFFU, 0xFFU, 0x40U, (s32) (*((u8 *) (((char *) hdrObj) + 0xE))));
    draw_palette_sprite((void *)(valObj), (s16)(*((s16 *) (((char *) valObj) + 6))), (s16)((s16) ((*((u16 *) (((char *) valObj) + 8))) + ((selFlags + i)[1] << 5))), (void *)(&textBuf));
    recTbl = gRecords;
    recIdx = *((u8 *) (((char *) (recTbl + i)) + 0x32));
    recOfs = recIdx * 0x28;
    recOfs += 0x44;
    format_to_buffer(&textBuf, &D_800A5D38, selFlags[i + 1] + 1, recTbl + recOfs);
    draw_palette_sprite((void *)(hdrObj), (s16)(*((s16 *) (((char *) hdrObj) + 6))), (s16)((s16) ((*((u16 *) (((char *) hdrObj) + 8))) + (selFlags[i + 1] << 5))), (void *)(&textBuf));
    itemIdx = 0;
    if (hasItems != 0)
    {
      rowCopy = i;
      rowFlagsPtr = &selFlags[i];
      do
      {
        i = itemIdx & 0xFF;
        if ((*((u16 *) (((recBase + i) * 2) + (gOrderState + 0x7DC0)))) != 0)
        {
          format_to_buffer(&textBuf, &D_800A5D40, (u16) (*((u8 *) (((char *) (((i * 4) + selFlags) + rowCopy)) + 9))));
          group_set_color(hdrObj, *((u8 *) (((char *) hdrObj) + 0xB)), *((u8 *) (((char *) hdrObj) + 0xC)), *((u8 *) (((char *) hdrObj) + 0xD)), (s32) (*((u8 *) (((char *) hdrObj) + 0xE))));
          draw_palette_sprite((void *)(hdrObj), (s16)((s16) ((((u16) (*((s16 *) (((char *) hdrObj) + 6)))) + (i * 0x2A)) + 0x44)), (s16)((s16) ((*((u16 *) (((char *) hdrObj) + 8))) + (rowFlagsPtr[1] << 5))), (void *)(&textBuf));
        }
        itemIdx += 1;
      }
      while (((u32) (itemIdx & 0xFF)) < nItems);
    }
    rowIdx += 1;
  }
  while (((u32) (rowIdx & 0xFF)) < 4U);
}
