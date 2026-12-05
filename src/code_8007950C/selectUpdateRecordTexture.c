#include "common.h"

extern void *gRecords;
s32 select_load_texture_pack();
s32 leagueSetFlag14();
extern void *gSelectState;
extern char stream_state[];
static inline void *inline_fn(char *arg0, int arg1)
{
  return *((void **) (arg0 + arg1));
}

/* Resets the select-state flag at 0x245, hands the stream group at 0x325A to
 * leagueSetFlag14, and when the record's value at 0x4E changed, stores it and
 * refreshes the record. Returns the sum of the group's and select state's
 * offsets (0xD and 0x238). */
/* Clears the select-state flag, runs leagueSetFlag14 on the stream group, reloads the record's texture pack when its value changed, and returns the group's and select state's offsets summed. */ s32 selectUpdateRecordTexture(void)
{
  u16 recValue;
  void *record;
  void *selState;
  *((s8 *) (((char *) gSelectState) + 0x245)) = 0;
  leagueSetFlag14(inline_fn(stream_state, 0x325A));
  selState = gSelectState;
  record = gRecords + ((*((u8 *) (((char *) (gRecords + (*((s8 *) (((char *) selState) + 0x228))))) + 0x32))) * 0x28);
  recValue = *((u16 *) (((char *) record) + 0x4E));
  if ((*((u8 *) (((char *) selState) + 0x237))) != recValue)
  {
    *((u8 *) (((char *) selState) + 0x237)) = (u8) recValue;
    select_load_texture_pack(record, selState);
    *((s8 *) (((char *) gSelectState) + 0x2BD)) = 1;
  }
  return (*((u8 *) (((char *) (((*((s16 *) (((char *) inline_fn(stream_state, 0x325A)) + 2))) * 0x14) + (*((void **) (((char *) inline_fn(stream_state, 0x325A)) + 0x10))))) + 0xD))) + (*((u8 *) (((char *) gSelectState) + 0x238)));
}
