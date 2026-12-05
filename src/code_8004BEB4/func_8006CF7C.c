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
  u16 v[1];
} Tbl6C;
extern Slot6C gBestTimeRecords[][4];
extern Code6C gRecordGlyphs[];
extern Tbl6C gSplitRecordIds;
extern s32 D_800ADF30[];
extern void recordPutGlyphs(s32,s32,s32,s32);

/* Loads the three record entries of split-screen slot i (ids in gSplitRecordIds, 0xFFFF = empty).
 * Each valid entry draws its name glyphs and stores its initials, flag bits and time value in gBestTimeRecords. */
/* Loads the three record entries of split-screen slot i (ids in gSplitRecordIds, 0xFFFF = empty). */ void fillSplitSlotRecords(u8 slot)
{
  Tbl6C *idTable = &gSplitRecordIds;
  u8 entry = 0;
  u32 recordId;
  s32 initialLetter;
  Code6C *glyphEntry;

  do
  {
    recordId = idTable->v[slot * 3 + entry];
    if (recordId != 0xFFFF)
    {
      glyphEntry = &gRecordGlyphs[recordId >> 14];
      recordPutGlyphs((u8)(entry),(u8)(0x17),(u8)(slot),(u8)(slot));
      gBestTimeRecords[slot][entry].c6 = ((glyphEntry->a >> 10) & 0x1F) + 0x41;
      gBestTimeRecords[slot][entry].c7 = ((glyphEntry->a >> 5) & 0x1F) + 0x41;
      initialLetter = (((u8 *) glyphEntry)[1] & 0x1F) + 0x41;
      recordId &= 0x3FFF;
      gBestTimeRecords[slot][entry].cC = 1;
      gBestTimeRecords[slot][entry].c8 = initialLetter;
      if (recordId & 1)
        recordId = -recordId;
      recordId = D_800ADF30[slot] - recordId;
      gBestTimeRecords[slot][entry].val = recordId;
      gBestTimeRecords[slot][entry].c4 = (glyphEntry->b >> 12) + (glyphEntry->a >> 15) * 16;
    }
    entry++;
  }
  while (entry < 3);
}
