#include "common.h"

s32 rebaseWords();
extern s32 gRebaseWordBase;
/* Adds gRebaseWordBase to a record's pointer fields at +0xC and +0x14, then rebases its word table. */ void rebaseRecord(void *record)
{
  s32 wordsAddr;
  *((s32 *) (((char *) record) + 0xC)) += gRebaseWordBase;
  wordsAddr = (*((s32 *) (((char *) record) + 0x14))) + gRebaseWordBase;
  *((s32 *) (((char *) record) + 0x14)) = wordsAddr;
  rebaseWords(wordsAddr, *((u16 *) (((char *) record) + 0x10)), gRebaseWordBase);
}
