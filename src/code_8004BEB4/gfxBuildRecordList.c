#include "common.h"

typedef struct 
{
  s32 a;
  s16 b;
  s16 c;
  s32 d;
  s32 e[4];
} GfxItemBlock;
typedef struct 
{
  u8 pad[0x64];
  u16 count;
  u8 pad2[2];
  u8 *records;
} GfxRecordList;
extern u8 D_800A1310[];
extern s32 poolAlloc(s32, s32);
extern void loadAndSortEntries(s32 *);
extern void gfx_draw_item_list(s32, s32 *, s32);
extern void *gfx_get_dl(s32);
extern void gfx_set_dl(s32, void *);
extern void heapFreeBlock(s32);

/* Builds a block of 8-byte records: sums their sizes to allocate a buffer, runs each
 * record's handler from D_800A1310 to fill it, then appends a G_ENDDL to the display list. */
void gfxBuildRecordList(GfxRecordList *list, s32 dlIndex)
{
  GfxItemBlock itemBlk;
  u32 *dlPtr;
  s32 totalSize = 0;
  s32 idx = 0;
  s32 recCount = list->count;
  u8 *rec = list->records;
  if (recCount)
  {
    do
    {
      totalSize += *((u16 *) (rec + 4));
      idx++;
      rec += 8;
    }
    while (idx < recCount);
  }
  idx = poolAlloc(1, totalSize * 0x22);
  itemBlk.a = idx;
  itemBlk.b = totalSize;
  itemBlk.c = 0;
  rec = list->records;
  idx = 0;
  itemBlk.d = itemBlk.a;
  if (recCount)
  {
    do
    {
      #ifdef PORT
      ((void (*)(s32 *, u8 *)) (uintptr_t) (*((s32 *) (D_800A1310 + ((*((u16 *) (rec + 6))) << 2)))))(&itemBlk.d, rec);
#else
      ((void (*)(s32 *, u8 *)) (*((s32 *) (D_800A1310 + ((*((u16 *) (rec + 6))) << 2)))))(&itemBlk.d, rec);
#endif
      rec += 8;
      idx++;
    }
    while (idx < recCount);
  }
  loadAndSortEntries(&itemBlk.a);
  gfx_draw_item_list(dlIndex, &itemBlk.a, *((s32 *) (((u8 *) list) + 0x50)));
  if (list->records && list->records)
  {
  }
  dlPtr = gfx_get_dl(dlIndex);
  dlPtr[0] = 0xDF000000;
  dlPtr[1] = 0;
  gfx_set_dl(dlIndex, dlPtr + 2);
  heapFreeBlock(itemBlk.a);
}
