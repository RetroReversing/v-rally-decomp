#include "common.h"

void *selectGetEntry(u32);

/* Stores value into the byte at offset 0x42 of the select entry for index. */
/* Stores a status byte (offset 0x42) in the select-list entry at entryIndex. */ void setSelectEntryStatus(char status, int unused, int entryIndex)
{
  ((u8 *)selectGetEntry(entryIndex))[0x42] = status;
}
