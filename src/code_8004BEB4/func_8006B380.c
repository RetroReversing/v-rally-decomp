#include "common.h"

s32 slotSetSelected(s32, s32);
s32 select_stream_char(u8, u8, u8);
extern void *gSelectState;
extern s32 stream_state;

/* Steps the stream entry chosen by select_stream_char: if its step count at +0x18 is non-zero it is
 * decremented and the new count is passed to slotSetSelected. Always returns 1. */
/* Decrements the step count (+0x18) of the stream entry picked by select_stream_char, if non-zero, and passes the new count to slotSetSelected. Always returns 1. */ s32 selectStepStreamSteps(s32 selectIdx) {
    u8 stepCount;
    u8 stepCountNext;
    char *slotGroup;
    char *entryPtr;

    slotGroup = *(char **)((char *)&stream_state + 0x32F2) + ((*(u8 *)(*(char **)((char *)&stream_state + 0x32F2) + *(s8 *)((char *)gSelectState + 0x228) + 0x32) * 0x28) + 0x44);
    entryPtr = slotGroup + (select_stream_char(*(u8 *)(*(char **)((char *)&stream_state + 0x32F2) + 0x1F), *(u8 *)(*(char **)((char *)&stream_state + 0x32F2) + 0x21), *(u8 *)(*(char **)((char *)&stream_state + 0x32F2) + 0x23)) & 0xFF);
    stepCount = *(u8 *)(entryPtr + 0x18);
    if (stepCount != 0) {
        stepCountNext = stepCount - 1;
        *(u8 *)(entryPtr + 0x18) = stepCountNext;
        slotSetSelected(selectIdx, stepCountNext & 0xFF);
    }
    return 1;
}
