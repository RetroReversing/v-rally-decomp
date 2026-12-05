#include "common.h"

extern u8 gCurCount;
extern u8 D_800ADFE1;
extern u8 *gCarList;
extern u8 gDecodeBlk[];
extern u8 *gRecords;

/* For a record in state 5, sums each of the four cars' per-lap values (from the car list)
   into the decode block row for this record, starting from the first lap or from the
   record's lap count. Then, if the record's flag 0x4000 is set and the smallest row value is
   at least 21, lowers the row's entry by 10. */
void raceUpdateLapRecord(void)
{
  u8 *lapRecord;
  u8 *recBase;
  u32 i;
  u8 *decodeBlk;
  u8 *carNode;
  u8 *lapFlag;
  u8 *rowAddr;
  u32 lapSum;
  u32 k;
  int rowOff;
  u32 *lapPtr;
  u32 rowIdx;
  u32 minValue;
  u32 *row;
  u8 *recordCopy;
  lapRecord = gRecords;
  if ((*((u16 *) (lapRecord + 0x1E))) != 5)
  {
    return;
  }
  decodeBlk = gDecodeBlk;
  rowOff = 0x118;
  i = 0;
  carNode = *((u8 **) gCarList);
  lapFlag = &D_800ADFE1;
  recBase = lapRecord;
  for (; i < 4; i += 1)
  {
    if (carNode == 0)
    {
      continue;
    }
    lapPtr = *((u32 **) (*((u8 **) (carNode + 0x6C))));
    lapSum = 0;
    lapPtr += 1;
    if ((*lapFlag) == 0)
    {
      lapSum = *lapPtr;
    }
    else
    {
      k = 0;
      if (k < (((u32) lapFlag[-1]) - 1))
      do
      {
        k += 1;
        lapSum += *lapPtr++;
      }
      while (k < (u32)(gCurCount - 1));
    }
    rowIdx = (*((u16 *) (recBase + 0x22))) << 4;
    #ifdef PORT
    rowAddr = decodeBlk + rowIdx + 0x118;
#else
    rowAddr = (u8 *) ((rowIdx + (u32) decodeBlk) + 0x118);
#endif
    #ifdef PORT
    *(u32 *) (rowAddr + (i << 2)) = lapSum;
#else
    *((u32 *) ((i << 2) + (u32) rowAddr)) = lapSum;
#endif
    carNode = *((u8 **) (carNode + 4));
  }

  recordCopy = gRecords;
  if ((*((u16 *) (recordCopy + 0x2C))) & 0x4000)
  {
    rowOff = 0x118;
    #ifdef PORT
    row = (u32 *) (decodeBlk + ((*((u16 *) (recordCopy + 0x22))) << 4) + rowOff);
#else
    row = (u32 *) ((((*((u16 *) (recordCopy + 0x22))) << 4) + (u32) decodeBlk) + rowOff);
#endif
    minValue = ~0U;
    for (i = 0; i < 4; i += 1)
    {
      if (row[i] < minValue)
      {
        minValue = row[i];
      }
    }
    if (minValue >= 21)
    {
      *((u32 *) ((decodeBlk + ((*((u16 *) (gRecords + 0x22))) << 4)) + 0x118)) = minValue - 10;
    }
  }
}
