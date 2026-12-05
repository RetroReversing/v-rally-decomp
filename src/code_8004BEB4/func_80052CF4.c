#include "common.h"

typedef struct 
{
  s32 w[4];
} SortKeys4;
typedef struct 
{
  u32 w[5];
} SortKeys;
typedef struct 
{
  s32 v;
} __attribute__((packed)) SortVal;
extern u8 gOrderState[];
extern u8 *gRecords;

/* Copies the 4 sort keys stored at gOrderState+0x7DB0 into `sortKeys` (slot 4 is zeroed) and the matching
 * record value (+0x44 of the record at gRecords + 40 * recIdx) into `sortVals`. Then bubble-sorts both
 * arrays together by key, ascending. */
void sortRecordKeysAndValues(SortKeys *sortKeys, SortVal *sortVals)
{
  u32 i;
  s32 changed;
  SortVal tmp;
  u32 keyA;
  u32 keyB;
  *((SortKeys4 *) sortKeys) = *((SortKeys4 *) (gOrderState + 0x7DB0));
  sortKeys->w[4] = 0;
  for (i = 0; i < 4; i++)
  {
    sortVals[i] = *((SortVal *) ((gRecords + (*(gRecords + i + 0x32) * 40)) + 0x44));
  }

  do
  {
    changed = 0;
    for (i = 4; i != 0; i--)
    {
      keyA = sortKeys->w[i];
      keyB = sortKeys->w[i - 1];
      if (keyB < keyA)
      {
        sortKeys->w[i] = keyB;
        sortKeys->w[i - 1] = keyA;
        tmp = sortVals[i];
        sortVals[i] = sortVals[i - 1];
        sortVals[i - 1] = tmp;
        changed = 1;
      }
    }

  }
  while (changed);
}
