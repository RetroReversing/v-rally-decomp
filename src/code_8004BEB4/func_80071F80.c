#include "common.h"

extern void *gSelectState;
extern s32 gSelectBuffer;
extern s32 updateStageRecordSelection;
extern s32 selectTeardownSubsystems;
extern s32 drawSelectListNodes;

s32 select_copy_entry_label(s32, s32);
s32 select_arm_if_clear();
s32 heapFreeBlock(s32);

/* Select-screen state entry: frees the block held in gSelectBuffer, clears the
 * select flag at +0x245, fills the slot name for arg1, then installs the three
 * state handlers (+0x288, +0x28C, +0x290) in gSelectState. */
s32 select_setup_handlers(s32 arg0, s32 arg1) {
    select_arm_if_clear();
    if (gSelectBuffer != 0) {
        heapFreeBlock(gSelectBuffer);
        gSelectBuffer = 0;
    }
    ((s8 *)gSelectState)[0x245] = 0;
    select_copy_entry_label(arg0, arg1);
    *(s32 **)((s8 *)gSelectState + 0x288) = &updateStageRecordSelection;
    *(s32 **)((s8 *)gSelectState + 0x28C) = &drawSelectListNodes;
    *(s32 **)((s8 *)gSelectState + 0x290) = &selectTeardownSubsystems;
    return 0;
}
