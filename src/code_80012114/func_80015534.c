#include "common.h"

typedef struct { s32 pad[3]; s32 vecA[3]; s32 vecB[3]; s32 pad2; } MirrorEntry;
typedef struct { MirrorEntry *list; u16 count; } MirrorTable;
extern MirrorEntry gMirrorSource[];
extern MirrorTable gMirrorTable;
extern char stream_state[];

/* Copies the mirrored entries of gMirrorSource into the frame list (table->list), negating their
 * vectors, and offsets two sets of entries when the track's kind is 2. Then sets the list count to 5. */
void buildMirroredVectorList(s32 unused0, char *slot)
{
  char pad[8];
  MirrorTable *table;
  MirrorEntry *list;
  MirrorEntry *dst;
  MirrorEntry *src;
  char *track;
  u32 i;
  s32 y, z;
  table = &gMirrorTable;
  slot += *(u16 *)(slot + 0x22) * 0x38 + 0x3C;
  *(MirrorTable **)(slot + 0x14) = table;
  list = table->list;
  i = 0;
  if (table->count != 0) {
    track = *(char **)(stream_state + 0x32F2);
    do {
      dst = &list[i];
      src = &gMirrorSource[i];
      dst->vecA[0] = -src->vecA[0];
      y = -src->vecA[1];
      dst->vecA[1] = -src->vecA[2]; dst->vecA[2] = y;
      dst->vecB[0] = -src->vecB[0];
      y = -src->vecB[1];
      dst->vecB[1] = -src->vecB[2]; dst->vecB[2] = y;
      if (*(u16 *)(track + 0xE) == 2) {
        if (i - 2 < 2) dst->vecA[2] -= 0x72;
        if (i - 5 < 3) dst->vecA[2] -= 0x72;
      }
      i++;
    } while (i < table->count);
  }
  table->count = 5;
}
