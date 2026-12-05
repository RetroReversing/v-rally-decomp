#include "common.h"

extern void *gSelectState;
extern s32 gSelectPendingValue;
extern u8 gOrderState[];
extern char stream_state[];
extern void records_apply_slot(s32);
extern s32 unpackRecord(u8);
extern s32 select_group_set_value(s32, s32);
extern s32 setupLeagueResultMenu(void);
extern s32 streamResetChannel(void);
extern s32 buildLinkPacket(void);

/* Re-checks the selection (byte at +0x229 of gSelectState) against the two 4-bit fields of
 * stream_state's word at +0x6E62 (the low nibble too when bits 8-9 equal 2). On a mismatch
 * it clears the state at gOrderState+0x7FCA and rebuilds the link packet. Then it applies
 * the selection, clears the flag at +0x24D and returns 0. */
/* Checks the selected slot against the stream's saved slot fields and resets the link state on mismatch, then applies the selection to the records and clears the pending flag. */ s32 selectSyncAndApply(void)
{
  s32 slotMismatch;
  s32 resetNeeded;
  s8 selectedSlot;

  selectedSlot = *(s8 *)((char *)gSelectState + 0x229);
  slotMismatch = (((u32) *(u32 *)((char *)stream_state + 0x6E62) >> 4) & 0xF) != selectedSlot;
  resetNeeded = slotMismatch;
  if ((((u32) *(u32 *)((char *)stream_state + 0x6E62) >> 8) & 3) == 2) {
    resetNeeded = slotMismatch & -((*(u32 *)((char *)stream_state + 0x6E62) & 0xF) != selectedSlot);
  }
  if (!(resetNeeded & 0xFF)) {
    *(s8 *)((char *)gOrderState + 0x7FCA) = 0;
    streamResetChannel();
    buildLinkPacket();
  }
  records_apply_slot((u8) *(s8 *)((char *)gSelectState + 0x229));
  unpackRecord((u8) *(s8 *)((char *)gSelectState + 0x229));
  select_group_set_value(0, 0);
  *(s8 *)((char *)gSelectState + 0x24D) = 0;
  gSelectPendingValue = setupLeagueResultMenu();
  return 0;
}
