#include "common.h"

extern u8 stream_state[];
extern void *gSelectState;
extern s32 gSelectBuffer;
extern void updateStageRecordSelection(void);
extern void selectTeardownSubsystems(void);
extern void drawSelectListNodes(void);
extern s32 select_copy_entry_state(s32, s32);
extern s32 selectSetActiveSub(s32, u16);
extern s32 select_copy_entry_label(s32);
extern s32 select_arm_if_clear(void);
extern s32 heapFreeBlock(s32);

/* Enters the stream-driven state: marks the current stream as state 5 with no pending
 * value, and when the lead track is type 3 installs this state's callbacks on the select
 * state; otherwise it just sets the flag and updates the stream entry. */
/* Enters the stream-driven state: marks the current stream as state 5 with no pending value, and when the lead track is type 3 installs this state's callbacks on the select state; otherwise it just sets the flag and updates the stream entry. */ s32 enterStreamSelectState(s32 entryIdx) {
    *(s16 *)(*(u8 **)(stream_state + 0x32F2) + 0x1E) = 5;
    *(u16 *)(*(u8 **)(stream_state + 0x32F2) + 0x22) = 0;
    if (!(*(u16 *)(*(u8 **)(stream_state + 0x32F2) + 0x2C) & 0x200)) {
        if (*(s16 *)(*(u8 **)(stream_state + 0x325A) + 2) == 3) {
            *(s8 *)((u8 *)gSelectState + 0x245) = 0;
            select_copy_entry_label(entryIdx);
            *(void **)((u8 *)gSelectState + 0x288) = updateStageRecordSelection;
            *(void **)((u8 *)gSelectState + 0x290) = selectTeardownSubsystems;
            *(void **)((u8 *)gSelectState + 0x28C) = drawSelectListNodes;
            select_arm_if_clear();
            if (gSelectBuffer != 0) {
                heapFreeBlock(gSelectBuffer);
                gSelectBuffer = 0;
                return 0;
            }
            return 0;
        }
        goto block_5;
    }
block_5:
    *(s8 *)((u8 *)gSelectState + 0x245) = 1;
    select_copy_entry_state(entryIdx, 0x21);
    selectSetActiveSub(entryIdx, *(u16 *)(*(u8 **)(stream_state + 0x32F2) + 0x22));
    return 0;
}
