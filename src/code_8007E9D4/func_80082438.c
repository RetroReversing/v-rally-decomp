#include "common.h"

extern int gStringEntryCount;
extern char *gStringEntryTable;
extern int D_800B7320;
extern unsigned short D_800C336A;
extern unsigned short D_800C3368;
extern int D_800C3354;
extern int inflateState;
extern int D_800C3340;
extern void * volatile gStreamSeekPos;
s32 strCpy();

/* Claims the next slot in the 0x2C-byte string entry table, copies `name` into
 * it and fills in the entry's default fields. Returns the new entry. */
/* Claims the next 0x2C-byte slot in gStringEntryTable, copies srcName into it and fills in the entry's default fields. Returns the new entry. */ char *stringEntryAppend(s32 srcName)
{
  s32 entryIndex;
  char *newEntry;
  entryIndex = gStringEntryCount;
  gStringEntryCount = entryIndex + 1;
  newEntry = gStringEntryTable + entryIndex * 0x2C;
  strCpy(newEntry, srcName);
  *(s32 *)(newEntry + 0x10) = D_800B7320;
  *(s32 *)(newEntry + 0x14) = *((s32 *)gStreamSeekPos + 1);
  *(u16 *)(newEntry + 0x1A) = D_800C336A;
  *(u16 *)(newEntry + 0x18) = D_800C3368;
  *(s32 *)(newEntry + 0x1C) = D_800C3354;
  *(s32 *)(newEntry + 0x28) = inflateState;
  *(s32 *)(newEntry + 0x24) = D_800C3340;
  *(s32 *)(newEntry + 0x20) = *(s32 *)gStreamSeekPos;
  return newEntry;
}
