#include "common.h"

typedef struct Stage
{
  s32 count;
  s32 pad[3];
  void (*fn)(void *, void *, s32, void *);
  s32 pad2[2];
} Stage;
static inline void *inline_fn(s32 *arg0)
{
  return (void *) arg0;
}

/* Runs stage `stageIndex` of the stage table at objCtx + 0xD0. When the stage has entries, copies each
 * entry's word pointed to by +0x1C into the word pointed to by +0x48 (one per count word, taken from the
 * stage), then calls the stage's handler with the entry as its last argument. */
void objRunStage(s32 stageIndex, u8 *objCtx, s32 unused, void *entryArg)
{
  int hasEntries;
  s32 buf[2];
  u32 i = 0;
  void *entry = entryArg;
  hasEntries = ((*((Stage **) (objCtx + 0xD0))) + stageIndex)->count != 0;
  if (hasEntries)
  {
    entry = inline_fn(((s32 *) objCtx) + stageIndex);
    do
    {
      ((s32 *) (*((s32 **) (((u8 *) entry) + 0x48))))[i] = ((s32 *) (*((s32 **) (((u8 *) entry) + 0x1C))))[i];
      i++;
    }
    while (i < ((u32) ((*((Stage **) (objCtx + 0xD0))) + stageIndex)->count));
  }
  ((*((Stage **) (objCtx + 0xD0))) + stageIndex)->fn(objCtx, objCtx, i, entry);
}
