#include "common.h"

extern u8 *D_800C7F8C;
extern void *D_800B5B44;
extern void *D_800C3518;
void objFreeTableBlocks(void *);
void heapFreeBlock(void *);
void streamFreeObject(void *);

/* Frees the table of 0x3C-byte entries at D_800C7F8C: for each entry with a block table at +0x38, frees that table's
 * blocks with objFreeTableBlocks and then frees the table block. Then frees D_800B5B44 and clears the three globals. */
void freeEntryTable(void)
{
  s32 i;
  s32 count;
  u8 *entry;
  u8 *info;
  s32 pad[2];

  info = D_800C7F8C;
  entry = *(u8 **)info;
  count = *(u16 *)(info + 4);
  i = 0;
  if (count > 0)
  {
    do
    {
      if (*(void **)(entry + 0x38) != NULL)
      {
        objFreeTableBlocks(entry);
        heapFreeBlock(*(void **)(entry + 0x38));
      }
      entry += 0x3C;
      i++;
    } while (i < *(u16 *)(info + 4));
  }
  streamFreeObject(D_800B5B44);
  D_800B5B44 = NULL;
  D_800C3518 = NULL;
  D_800C7F8C = NULL;
}
