#include "common.h"

typedef struct Slot6C
{
  s32 val;
  u8 c4;
  u8 c5;
  u8 c6;
  u8 c7;
  u8 c8;
  u8 c9[3];
  u8 cC;
  u8 cD[3];
} Slot6C;
typedef struct Code6C
{
  u16 a;
  u16 b;
  u8 pad[10];
} Code6C;
typedef struct Tbl6C
{
  u8 pad[0xE2];
  u16 v[96];
  u16 w[3];
} Tbl6C;
extern Slot6C gBestTimeRecords[][4];
extern Code6C gRecordGlyphs[];
extern Tbl6C gSplitRecordIds;
extern s32 D_800ADF30[];
extern void recordPutGlyphs(s32,s32,s32,s32);

/* For each of the three split-record ids, looks up its glyph entry and fills
   the matching display slot in row 16: the three letters, the value and the
   colour nibble. */
/* For each of the three split-record ids, looks up its glyph entry and fills the matching display slot in row 16: the three letters, the value and the colour nibble. */ void fillRow16Records(void)
{
  Tbl6C *splitIds = &gSplitRecordIds;
  u8 slot = 0;
  u32 recordId;
  s32 letter;
  Code6C *glyph;

  do
  {
    recordId = splitIds->w[slot];
    if (recordId != 0xFFFF)
    {
      glyph = &gRecordGlyphs[recordId >> 14];
      recordPutGlyphs((u8)(slot),(u8)(0x18),(u8)(0),(u8)(0));
      gBestTimeRecords[16][slot].c6 = ((glyph->a >> 10) & 0x1F) + 0x41;
      gBestTimeRecords[16][slot].c7 = ((glyph->a >> 5) & 0x1F) + 0x41;
      letter = (((u8 *) glyph)[1] & 0x1F) + 0x41;
      recordId &= 0x3FFF;
      gBestTimeRecords[16][slot].c8 = letter;
      if (recordId & 1)
        recordId = -recordId;
      recordId = D_800ADF30[16] - recordId;
      gBestTimeRecords[16][slot].val = recordId;
      gBestTimeRecords[16][slot].c4 = (glyph->b >> 12) + (glyph->a >> 15) * 16;
    }
    slot++;
  }
  while (slot < 3);
}
