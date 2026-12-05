#include "common.h"

extern char stream_state[];
s32 slotSetSelected(s32 a, s32 b);

/* Reads the flags word at +0x2A of the current stream slot. Bit 0x4000 clears
 * and selects 2, bit 0x2000 clears and selects 1, bit 0x1000 clears alone; the
 * chosen value is passed to slotSetSelected for slot 0x1B. */
/* Consumes one select request from the current stream slot's flags word (bits 0x4000, 0x2000, 0x1000) and reports it to slotSetSelected for slot 0x1B. */ s32 slotConsumeSelectFlag(void) {
    s32 selection;
    u16 slotFlags;

    slotFlags = *(u16 *)(*(void **)(stream_state + 0x32F2) + 0x2A);
    selection = 0;
    if (slotFlags & 0x4000) {
        *(u16 *)(*(void **)(stream_state + 0x32F2) + 0x2A) = (u16) (slotFlags & 0xBFFF);
        selection = 2;
    } else if (slotFlags & 0x2000) {
        *(u16 *)(*(void **)(stream_state + 0x32F2) + 0x2A) = (u16) (slotFlags & 0xDFFF);
        selection = 1;
    } else if (slotFlags & 0x1000) {
        *(u16 *)(*(void **)(stream_state + 0x32F2) + 0x2A) = (u16) (slotFlags & 0xEFFF);
    }
    slotSetSelected(0x1B, selection);
    return 0;
}
