#include "common.h"

void *find_entry_by_name(s32 *, s32);
s32 findObjectById(s32);
void *poolAllocNode(s32, s32);
s32 pool_alloc_cleared_node();
extern s32 D_800A0130;
extern s32 stream_state;

/* Looks up the object with id `id` and the entry named `name`, then allocates a 0x1C-byte record
 * for them. The record stores a fresh value, the entry's two fields and a link to the entry. */
/* Looks up the object with id and the entry named name, stores the object in the stream state, then allocates a 0x1C-byte record that holds a fresh value, the entry's two fields and a link to the entry. */ void *streamBindObjectEntry(s32 id, s32 name)
{
  s32 obj;
  char *streamState;
  void *record;
  int objList;
  void *entry;
  obj = findObjectById(id & 0xFF);
  streamState = (char *) (&stream_state);
  *((s32 *) (streamState + 0x7CD6)) = obj;
  objList = obj + 0x28;
  entry = find_entry_by_name(&D_800A0130, name);
  record = poolAllocNode(objList, 0x1C);
  *((s32 *) (((char *) record) + 0x10)) = pool_alloc_cleared_node();
  *((s32 *) (((char *) record) + 0x14)) = (s32) (*((s32 *) (((char *) entry) + 0xC)));
  *((s32 *) (((char *) record) + 0x18)) = (s32) (*((s32 *) (((char *) entry) + 0x10)));
  *((void **) (((char *) record) + 0xC)) = entry;
  return record;
}
