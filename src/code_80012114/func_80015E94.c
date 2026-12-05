#include "common.h"

s32 upcaseStringInPlace();
s32 memset();
s32 strCpy();

/* Looks up an entry by a 4-character key and its second word, scanning the 56-byte entries that follow the header at offset 60; returns the match or NULL. */
void *findTableEntryByName(void *table, void *name)
{
  s32 keyWords[3];
  s32 entryOff;
  s32 visited;
  s32 n;
  s32 done;
  s32 key;
  s32 *keyWord2;
  void *entry;
  s32 count;

  upcaseStringInPlace(name);
  memset(keyWords, 0, 12);
  strCpy(keyWords, name);
  visited = 0;
  count = *((u16 *) (((u8 *) table) + 32));
  keyWord2 = &keyWords[1];
  if (count >= visited)
  {
    key = keyWords[0];
    n = count;
    entryOff = 60;
    do
    {
      entry = (char *) ((u8 *) table);
      entry += entryOff;
      visited++;
      if ((*((s32 *) entry)) == key)
      {
        if ((*((s32 *) (((u8 *) entry) + 4))) == (*keyWord2))
        {
          return entry;
        }
      }
      done = n < visited;
      entryOff += 56;
    }
    while (!done);
  }
  return NULL;
}
