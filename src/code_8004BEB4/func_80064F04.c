#include "common.h"

s32 selectResetText(s32, s32);
s32 select_arm_if_clear();
s32 slotRecordWriteConfig();
s32 heapFreeBlock(s32);
extern void *gSelectState;
extern s32 gSelectBuffer;
extern s32 selectEmptyHook;
extern s32 hud_draw_counter_text;

/* Frees the block held in gSelectBuffer if there is one, runs selectResetText with the
   argument, points the two select-state hooks at selectEmptyHook and hud_draw_counter_text,
   and then calls slotRecordWriteConfig. Returns 0. */
/* Frees the select buffer if present, resets the select text, installs the select-state hooks, then calls slotRecordWriteConfig. Returns 0. */ s32 selectRestartWithHooks(s32 textArg0, s32 textArg1)
{
    select_arm_if_clear();
    if (gSelectBuffer != 0) {
        heapFreeBlock(gSelectBuffer);
        gSelectBuffer = 0;
    }
    selectResetText(textArg0, textArg1);
    *(s32 **)((s8 *)gSelectState + 0x288) = &selectEmptyHook;
    *(s32 **)((s8 *)gSelectState + 0x28C) = &hud_draw_counter_text;
    slotRecordWriteConfig();
    return 0;
}
