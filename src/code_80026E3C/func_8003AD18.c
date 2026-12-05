#include "common.h"

s32 format_time_text(s32, void *);
extern u8 gTimeModeChars[];

/* Clears the 'changed' flag (bit 4) of obj, sets it again when its target has bit 0x100 in
 * the state word at 0x14, shows the target's value when obj's digit slot is 0, and stores
 * the digit character for obj's current slot at 0x7A. An index of -1 shows the blank form. */
/* Clears the 'changed' flag (bit 4) of the time display, sets it again when its source has bit 0x100 in its state word, and stores the digit for the current slot at 0x7A. A timeIndex of -1 shows the blank form. */ void updateTimeDigitDisplay(void *obj) {
    s32 flagWord;
    s32 timeIndex;
    s32 digitChar;
    void *srcObj;

    flagWord = *(s32 *)((u8 *)obj + 0x80) & ~4;
    *(s32 *)((u8 *)obj + 0x80) = flagWord;
    srcObj = *(void **)(*(u8 **)((u8 *)obj + 0xA8) + 0x24);
    if (srcObj != NULL) {
        timeIndex = *(s32 *)(*(u8 **)((u8 *)srcObj + 0x70) + 0x28);
        if (*(s32 *)((u8 *)srcObj + 0x14) & 0x100) {
            *(s32 *)((u8 *)obj + 0x80) = flagWord | 4;
        }
        if ((*(u16 *)((u8 *)obj + 0x78) == 0) && (timeIndex != -1)) {
            format_time_text(((s32 *)*(u8 **)((u8 *)srcObj + 0x6C))[1], gTimeModeChars);
        }
        if (timeIndex == -1) {
            format_time_text(0, gTimeModeChars);
            digitChar = 0xE;
        } else {
            digitChar = gTimeModeChars[*(u16 *)((u8 *)obj + 0x78)] - 0x30;
        }
        *(s16 *)((u8 *)obj + 0x7A) = digitChar;
    }
}
