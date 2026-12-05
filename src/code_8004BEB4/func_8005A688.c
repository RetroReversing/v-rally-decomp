#include "common.h"

/* Looks up the entry at index, then returns the handler pointer from the select state table indexed by the entry's type byte. */ extern u8 *gSelectState;
void *selectGetEntry(u32 index);

void *select_get_entry_handler(u32 index)
{
  return *(void **)(gSelectState + *((s8 *)selectGetEntry(index) + 0xE) * 4 + 0xE4);
}
