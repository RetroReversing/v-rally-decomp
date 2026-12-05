#include "common.h"

s32 text_load_and_parse();
s32 strCmp();
extern char D_800A47B4[];

/* Loads the text files named by a record's list: when the record holds more than four entries and
 * its name at +0x98 is not the default "DIRECT" string, calls text_load_and_parse once for each entry
 * past the fourth (entries are 0x4C bytes apart, starting at +0xE4). */
void recordLoadTextEntries(void *rec)
{
  char pad[8];
  s32 nameOff;
  s32 *countPtr;
  s32 count;
  s32 scratch;
  s32 entryPos;
  s32 countOff;
  s32 *entryKey;
  u32 done;
  scratch = *((s32 *) (((char *) rec) + 0x44));
  scratch = scratch < 4;
  if (scratch == 0)
  {
    entryKey = &D_800A47B4;
    ;
    if (strCmp(rec + 0x98, &D_800A47B4) != 0)
    {
      countPtr = (s32 *) (((char *) rec) + 0x44);
      count = *countPtr;
      entryKey = &D_800A47B4;
      countOff = count;
      scratch = count - 4;
      done = 0;
      if (scratch != 0)
      {
        scratch = count * 4;
        scratch = countOff * 5;
        scratch = count * 0x14;
        scratch = count * 0x13;
        countOff = count * 0x4C;
        do
        {
          nameOff = countOff;
          entryPos = 0xE4;
          do
          {
            ;
            entryKey = rec + entryPos;
            text_load_and_parse(rec + nameOff, entryKey);
            scratch = *((s32 *) (((char *) rec) + 0x44));
            done += 1;
            scratch -= 4;
            scratch = (u32) scratch;
            scratch = done < scratch;
            entryPos += 0x4C;
          }
          while (scratch != 0);
        }
        while (0);
      }
    }
  }
}
