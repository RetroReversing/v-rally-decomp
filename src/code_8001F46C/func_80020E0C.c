#include "common.h"

extern u8 D_800ADFE1;
extern u32 LEADERBOARD_FILL_DEFAULT;
extern s32 gPadFlags, gRecordTimeScale;
extern u8 D_800A1210;
extern char gGameState[], stream_state[];
void timedNodeTickFrame(void *);
void voice_queue_add_slot(s32);

/* Walks the node list from listHead: ticks each node's timer record, counts down
 * timed events, and queues voice slots when a countdown expires. */
void updateTimedNodeList(void **listHead)
{
  s32 timeLeft, ctrlKind, ticks;
  u16 stateFlags;
  char *nodeBase;
  void *timerRec, *timerNow, *ctrl, *timerRec2, *timerRec3, *nodeCtrl, *timerRec4, *timerRec5;
  void *node, *target;

  node = *listHead;
  if (node != NULL)
  do {
    if (*(s32 *)((char *)*(void **)((char *)node + 0x6C) + 0x34) != 0) {
      if (*(u16 *)((char *)*(void **)(stream_state + 0x32F2) + 0x1E) == 0 &&
          *(s32 *)*(void **)((char *)node + 0x48) >= 4 && D_800A1210 && D_800ADFE1)
        timedNodeTickFrame(node);
      timerRec = *(void **)((char *)node + 0x6C);
      *(s32 *)((char *)timerRec + 0x34) -= 1;
      if (*(s32 *)((char *)*(void **)((char *)node + 0x6C) + 0x34) <= 0)
        *(s32 *)((char *)node + 0x14) &= ~0x10;
    }
    if (!(*(s32 *)((char *)node + 0x14) & 0x190)) {
      timedNodeTickFrame(node);
      timerRec2 = *(void **)((char *)node + 0x6C);
      if (LEADERBOARD_FILL_DEFAULT < *(u32 *)((char *)timerRec2 + 4))
        *(u32 *)((char *)timerRec2 + 4) = LEADERBOARD_FILL_DEFAULT;
      timerRec3 = *(void **)((char *)node + 0x6C);
      ++*(s32 *)((char *)timerRec3 + 0x20);
      timerNow = *(void **)((char *)node + 0x6C);
      if (*(s32 *)((char *)timerNow + 0x20) == gRecordTimeScale) {
        *(s32 *)((char *)timerNow + 0x20) = 0;
        timerRec4 = *(void **)((char *)node + 0x6C);
        timeLeft = *(s32 *)((char *)timerRec4 + 0x10);
        nodeBase = (char *)node;
        if (timeLeft != 0) {
          *(s32 *)((char *)timerRec4 + 0x10) = timeLeft - 1;
        } else {
          ctrl = *(void **)((char *)node + 0x48);
          ctrlKind = *(s32 *)ctrl;
          if (ctrlKind < 5 && !(gPadFlags & 0x800)) {
            stateFlags = *(u16 *)((char *)*(void **)(stream_state + 0x32F2) + 0x1E);
            if (stateFlags != 0 && stateFlags != 5 &&
                !(*(u16 *)((char *)*(void **)(stream_state + 0x32F2) + 0x2C) & 8)) {
              if (*(u16 *)((char *)*(void **)(stream_state + 0x32F2) + 0xE) == 2) {
                if (ctrlKind != 0)
                  goto pick_node_self;
                target = *(void **)((char *)node + 4);
                goto pick_node_done;
pick_node_self:
                target = *(void **)((char *)node + 0);
pick_node_done:
                if ((*(s32 *)((char *)target + 0x14) & 0x300) != 0x100)
                  *(s32 *)((char *)*(void **)((char *)node + 0x48) + 0x20) = 9;
              } else
                *(s32 *)((char *)ctrl + 0x20) = 9;
            }
          }
        }
      }
    }
    nodeCtrl = *(void **)((char *)node + 0x48);
    if (*(s32 *)nodeCtrl < 4) {
      if (*(s32 *)((char *)node + 0x14) & 0x20) {
        if (*(s32 *)((char *)nodeCtrl + 0x20) == 0 &&
            *(s32 *)((char *)*(void **)((char *)node + 0x6C) + 0x1C) == 0x78)
          voice_queue_add_slot(0x11);
        timerRec5 = *(void **)((char *)node + 0x6C);
        ticks = *(s32 *)((char *)timerRec5 + 0x1C) - 1;
        *(s32 *)((char *)timerRec5 + 0x1C) = ticks;
        if (ticks == -1)
          *(s32 *)((char *)*(void **)((char *)node + 0x6C) + 0x1C) = 0xB8;
      } else
        *(s32 *)((char *)*(void **)((char *)node + 0x6C) + 0x1C) = 0xB8;
    }
    node = *(void **)((char *)node + 4);
  } while (node != NULL);
}
