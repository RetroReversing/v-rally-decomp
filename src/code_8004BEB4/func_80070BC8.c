#include "common.h"

s32 selectResetText(void);
s32 select_arm_if_clear(void);
s32 slotRecordWriteConfig(void);
s32 heapFreeBlock(s32);
extern char *gSelectState;
extern s32 gSelectBuffer;
extern s32 setLeagueResultSlots;
extern s32 selectDrawPercentLabel;

/* Resets the select screen: clears its text, re-points its two callbacks at the
 * default handlers, and frees the select buffer if one is allocated. */
/* Resets the select screen: clears its text, re-points its two callbacks at the default handlers, and frees the select buffer if one is allocated. */ s32 resetSelectScreenHooks(void)
{
    selectResetText();
    *(s32 **)(gSelectState + 0x288) = &setLeagueResultSlots;
    *(s32 **)(gSelectState + 0x28C) = &selectDrawPercentLabel;
    select_arm_if_clear();
    if (gSelectBuffer != 0) {
        heapFreeBlock(gSelectBuffer);
        gSelectBuffer = 0;
    }
    slotRecordWriteConfig();
    return 0;
}
