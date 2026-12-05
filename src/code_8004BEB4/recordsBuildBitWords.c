#include "common.h"

extern s32 gRecordBitWords;
extern s32 gNibbleBitTable;
extern s32 gRecords;
extern s32 contClearEntryWords();
extern s32 ctrlApplyFieldPairs(s32, s32 *, s32);

/* For the first two records in gRecords: takes the record's 32-bit mask at +0x68, maps each of
 * its eight 4-bit nibbles through gNibbleBitTable into an 8-byte stride of gRecordBitWords (one
 * word per nibble), then passes each record on to contClearEntryWords and ctrlApplyFieldPairs. */
void recordsBuildBitWords(void)
{
  int rec;
  s8 recIdx;
  s8 recIndex;
  s32 records;
  s32 indexTable;
  s32 recId;
  s8 nibbleIdx;
  u32 nibbles;
  s32 outOff;
  recIdx = 0;
  indexTable = gRecords + 0x32;
  do
  {
    recIndex = recIdx;
    records = gRecords;
    recId = *((u8 *) (indexTable + recIndex));
    rec = records + (recId * 0x28);
    nibbles = *((u32 *) (rec + 0x68));
    nibbleIdx = 0;
    do
    {
      outOff = nibbleIdx << 24;
      *((s32 *) (((char *) (&gRecordBitWords)) + (outOff >> 21))) = *((s32 *) (((char *) (&gNibbleBitTable)) + ((nibbles & 0xF) * 4)));
      nibbles >>= 4;
      nibbleIdx = (s8) (nibbleIdx + 1);
    }
    while (nibbleIdx < 8);
    contClearEntryWords(recIdx & 0xFF);
    ctrlApplyFieldPairs(recIdx & 0xFF, &gRecordBitWords, 0xC);
    recIdx = (s8) (recIdx + 1);
  }
  while (recIdx < 2);
}
