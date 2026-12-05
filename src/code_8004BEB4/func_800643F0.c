#include "common.h"

typedef struct { u8 b; u8 pad[0x17]; } E18;
extern E18 D_800C7FA1[];
extern u8 gLeaderFlag;
extern u8 gStreamPhase;
extern u8 *gSelectState;
extern char stream_state[];
void select_arm_if_clear(void);
void select_reset_all(s32, s32);
void select_request_reset(s32, s32);

/* Starts a new select round: resets the select state, and when the current
   stream header has flag 0x800 set, sets up the 4-entry slot table from the low
   two bits of its byte 0x23 and clears the header's timer word. Then marks the
   state as 1 and returns 0. */
s32 selectStartRound(s32 arg0, s32 arg1)
{
  u8 *streamHdr;
  u8 *streamHdr2;
  u8 slot;
  u32 leaderIdx;
  u16 oldTimer;

  select_arm_if_clear();
  select_reset_all(arg0, arg1);
  slot = 1;
  gSelectState[0x2BD] = 1;
  streamHdr = *(u8 **)(stream_state + 0x32F2);
  if (*(u16 *)(streamHdr + 0x2C) & 0x800) {
    *(s16 *)(streamHdr + 0x1E) = 8;
    leaderIdx = streamHdr[0x23] & 3;
    D_800C7FA1[0].b = leaderIdx;
    if (leaderIdx == 0) { gLeaderFlag = slot; } else { gLeaderFlag = 0; }
    leaderIdx &= 0xFF;
    do {
      if (slot == leaderIdx) {
        D_800C7FA1[slot].b = 0;
        slot++;
      } else {
        D_800C7FA1[slot].b = slot;
        slot++;
      }
    } while (slot < 4);
    streamHdr2 = *(u8 **)(stream_state + 0x32F2);
    oldTimer = *(u16 *)(streamHdr2 + 0x20);
    *(u16 *)(streamHdr2 + 0x20) = 0;
    *(u16 *)(streamHdr2 + 0x22) = oldTimer;
  }
  gStreamPhase = 1;
  select_request_reset(0, 0);
  return 0;
}
