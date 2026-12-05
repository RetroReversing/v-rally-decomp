#include "common.h"

extern void *gRecords;
s32 slotSetSelected();
extern void *gSelectState;
extern char stream_state[];

/* Toggles bit 0 of the flags byte (+0x48) of the currently selected record (0x28
 * bytes each, index at gSelectState+0x22A), then sets slot 0x1C to that bit. */
/* Toggles bit 0 of the flags byte of the currently selected record, then reports that bit to slot 0x1C. */ s32 selectToggleRecordFlag(void)
{
  u8 flags;
  u8 newFlags;
  char *flagsPtr;
  void *record;
  record = gRecords + ((*((s8 *) (((char *) gSelectState) + 0x22A))) * 0x28);
  flags = *((u8 *) (((char *) record) + 0x48));
  if (flags & 1)
  {
    newFlags = flags & 0xFE;
  }
  else
  {
    newFlags = flags | 1;
  }
  *((u8 *) (((char *) record) + 0x48)) = newFlags;
  flagsPtr = ((char *) (gRecords + ((*((s8 *) (((char *) gSelectState) + 0x22A))) * 0x28))) + 0x48;
  slotSetSelected(0x1C, (((u8) (*((u8 *) flagsPtr))) >> 0) & 1);
  return 0;
}
