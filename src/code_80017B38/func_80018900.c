#include "common.h"

void itemFreeSubBlocks(void *);
void freeIdleItemBlocks(void *);
void heapFreeBlock(s32);
typedef struct { u8 pad[0x74]; s32 heapBlock; u8 pad78[0x94 - 0x78]; } ItemEntry;
typedef struct { ItemEntry *items; u16 count; } ItemList;

/* Frees every item in the item list stored at owner->+0x44: each item's heap block,
 * then its two cleanup callbacks. */
void itemListFreeAll(void *owner)
{
  ItemList *list = (ItemList *)(*(char **)((char *)owner + 8) + 0x44);
  s32 i;
  ItemEntry *items;
  if (list->count != 0)
  {
    items = list->items;
    for (i = 0; i < list->count; i++)
    {
      heapFreeBlock(items[i].heapBlock);
      freeIdleItemBlocks(&items[i]);
      itemFreeSubBlocks(&items[i]);
    }
  }
}
