#include "common.h"

void slotSetSelected(s32, s32);
extern u8 stream_state[];

/* Toggles option flag at offset 0x38 in the stream state sub-struct, and updates slot 0x1D selection. */
/* Toggles the flag at +0x38 in the stream sub-struct and passes the new value to slotSetSelected for slot 0x1D. */ s32 toggleSlot1DSelected(void) {
    u16 *streamSub;
    u16 newFlag;

    streamSub = *(u16 **)&stream_state[0x32F2];
    newFlag = 1 - streamSub[0x38 / sizeof(u16)];
    streamSub[0x38 / sizeof(u16)] = newFlag;
    slotSetSelected(0x1D, newFlag);
    return 0;
}
