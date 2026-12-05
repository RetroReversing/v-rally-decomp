#include "common.h"

extern char gGameState[];
extern char stream_state[];
extern u8 D_8009BBBC;
extern char D_15DB10[];
extern char D_BB9470[];
void addPosBiasWords(void *, s32);
void animObjUpdate(void *);
void entryListFrameUpdate(void *);
void entryListMarkFirstType1(s32);
void *findEntryById(s32);
void resetAndBuildEntryTable(void *, s32, s32);
typedef struct ObjList
{
  u8 *entries;
  u16 count;
} ObjList;

/* Activates an object list `list` of 0x3C-byte entries: resets every entry,
 * makes `list` the current list and points its active-entry slot at the entry
 * chosen by the state record. Then sets the flag bits on the selected entry's
 * object, depending on the mode byte, and finishes with the list setup routine
 * (or the fallback block copy when D_8009BBBC is set). Returns `list`. */
void *activateEntryList(ObjList *list)
{
  ObjList *self;
  u8 *cur;
  s32 i;
  s32 n;
  u8 *entry;
  s32 *obj;
  u8 *stateRec;
  u16 curIdx;
  s32 selIdx;
  u8 *entry2;
  s32 objId;
  s32 offset;
  s32 pad[2];
  addPosBiasWords(list, 1);
  cur = list->entries;
  n = list->count;
  i = 0;
  self = list;
  if (n > 0)
  {
    do
    {
      animObjUpdate(cur);
      i += 1;
      cur += 0x3C;
    }
    while (i < self->count);
  }
  stateRec = *((u8 **) (stream_state + 0x7CD2));
  curIdx = *((u16 *) (stateRec + 0x10));
  offset = curIdx * 0x3C;
  selIdx = *((s32 *) (stream_state + 0x3262));
  *((void **) (stream_state + 0x7CDE)) = list;
  ((ObjList *) (stream_state + 0x326A))->entries = self->entries + offset;
  entry = self->entries + (selIdx * 0x3C);
  if ((*((u8 *) (gGameState + 0x6C01))) == 1)
  {
    entryListMarkFirstType1(*((s32 *) (entry + 0x24)));
  }
  obj = findEntryById(*((s32 *) (entry + 0x24)));
  if ((*((u8 *) (gGameState + 0x6C01))) == 1)
  {
    obj[4] &= ~2;
    obj[4] &= ~1;
    obj[4] &= ~0x10;
  }
  else
  {
    obj[4] = (obj[4] | 2) & (~1);
    *((s32 *) ((*((u8 **) (stream_state + 0x326A))) + 0x10)) |= 4;
  }
  stateRec = *((u8 **) (stream_state + 0x7CD2));
  curIdx = *((u16 *) (stateRec + 0x10));
  entry2 = self->entries;
  entry2 += ((s32) curIdx) * 0x3C;
  objId = *((s32 *) (entry2 + 0x24));
  *((u8 **) (stream_state + 0x326A)) = entry2;
  obj = findEntryById(objId);
  if ((*((u8 *) (gGameState + 0x6C01))) == 1)
  {
    obj[4] = (obj[4] & (~2)) | 0x11;
  }
  else
  {
    obj[4] = (obj[4] & (~2)) | 1;
  }
  if (D_8009BBBC == 0)
  {
    entryListFrameUpdate(self);
  }
  else
  {
    resetAndBuildEntryTable(D_15DB10, D_BB9470 - D_15DB10, 1);
  }
  return list;
}
