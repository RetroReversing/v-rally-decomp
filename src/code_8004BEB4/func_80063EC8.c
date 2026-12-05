#include "common.h"

s32 select_copy_entry_label(s32, s32);
s32 select_arm_if_clear();
s32 heapFreeBlock(s32);
extern char *gSelectState;
extern s32 gSelectBuffer;
extern char stream_state[];
extern char setup_stage_results[];
extern char selectShutdownPendingThunk[];
extern char drawSelectListItems[];

/* Resets the select and stream state, frees the cached block if there is one, and
   installs the select-state callback table. */
/* Resets the select and stream state, frees the cached select buffer, and installs the select-state callback table. */ s32 resetSelectState(s32 entryLabelA, s32 entryLabelB) {
    *(s8 *)(gSelectState + 0x245) = 0;
    *(s16 *)(*(char **)(stream_state + 0x32F2) + 0x1E) = 0;
    select_arm_if_clear();
    if (gSelectBuffer != 0) {
        heapFreeBlock(gSelectBuffer);
        gSelectBuffer = 0;
    }
    select_copy_entry_label(entryLabelA, entryLabelB);
    *(char **)(gSelectState + 0x288) = setup_stage_results;
    *(char **)(gSelectState + 0x28C) = drawSelectListItems;
    *(char **)(gSelectState + 0x290) = selectShutdownPendingThunk;
    return 0;
}
