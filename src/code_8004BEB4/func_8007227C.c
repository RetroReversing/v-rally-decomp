#include "common.h"

s32 asset_list_teardown();
s32 selectResetText(s32, s32);
s32 select_arm_if_clear();
extern void *gSelectState;
extern s8 gStreamPhase;
extern s32 updateStageRecordSelection;
extern s32 selectTeardownSubsystems;
extern s32 drawSelectListNodes;

/* Resets the select screen: clears the stream phase, points the three select-state
 * callbacks at their handlers, and tears down the asset list. */
s32 select_init_handlers(s32 arg0, s32 arg1)
{
    select_arm_if_clear();
    selectResetText(arg0, arg1);
    gStreamPhase = 0;
    *(s32 **)((char *)gSelectState + 0x288) = &updateStageRecordSelection;
    *(s32 **)((char *)gSelectState + 0x290) = &selectTeardownSubsystems;
    *(s32 **)((char *)gSelectState + 0x28C) = &drawSelectListNodes;
    asset_list_teardown();
    return 0;
}
