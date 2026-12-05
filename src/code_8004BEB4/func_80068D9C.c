#include "common.h"

extern u8 *gSelectState;
extern u8 stream_state[];
void *selectGetEntry(u32);
extern void slotSetSelected(s32 arg0, s32);
extern void select_mark_pending(s32);
extern void recordSetByte9(void *, s32, s32);

/* Looks up this select-state's stream record (0x28 bytes each, index at +0x22A). If its 0x10 flag is
 * set, clears it, sends sound/event 0x17 and writes a 6-byte record from the select state's
 * sub-block (bytes 0xB..0xD) to selectGetEntry's buffer; otherwise calls select_mark_pending. Returns 0. */
/* Checks the selected stream record's 0x10 flag. If set, clears it, plays sound 0x17 and copies the select sub-block into a new entry; otherwise marks the select as pending. */ s32 selectFlushStreamRecord(s32 arg0)
{
  u8 *streamRec;
  u8 *selectState;
  u8 *entry;
  u8 recFlags;
  selectState = gSelectState;
  streamRec = (*((u8 **) (stream_state + 0x32F2))) + ((*((s8 *) (selectState + 0x22A))) * 0x28);
  recFlags = streamRec[0x48];
  if (recFlags & 0x10)
  {
    entry = *((u8 **) (selectState + 0xC));
    streamRec[0x48] = recFlags & 0xEF;
    selectState = entry + 4;
    recordSetByte9(*((void **) (stream_state + 0x325A)), 0x17, 1);
    entry = selectGetEntry(6);
    entry[0xF] = selectState[0xB];
    entry[0x10] = selectState[0xC];
    entry[0x11] = selectState[0xD];
    slotSetSelected(arg0, 0);
  }
  else
  {
    select_mark_pending(arg0);
  }
  return 0;
}
