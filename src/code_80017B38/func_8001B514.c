#include "common.h"

void *memset(void *, s32, s32);

/* Resets a 0x28-byte sound/select state block: clears it, sets the mode bytes and the four per-slot flag groups
 * to 1, zeroes the four 16-bit slot values, and stores the default timing and magic word. */
void resetSoundStateBlock(void *state) {
    s32 shifted;
    s32 slotIdx;
    s8 nextSlot;
    s8 slot;
    void *slotEntry;

    memset(state, 0, 0x28);
    slot = 0;
    *(s16 *)((s8 *)state + 0xC) = 0;
    *(s8 *)((s8 *)state + 9) = 1;
    do {
        shifted = slot << 0x18;
        nextSlot = slot + 1;
        slot = nextSlot;
        slotIdx = shifted >> 0x18;
        slotEntry = state + slotIdx;
        *(s8 *)((s8 *)slotEntry + 0x10) = 1;
        *(s8 *)((s8 *)slotEntry + 0x14) = 1;
        *(s8 *)((s8 *)slotEntry + 0x18) = 1;
        *(s16 *)((s8 *)state + (slotIdx * 2) + 0x1C) = 0;
    } while (nextSlot < 4);
    *(s16 *)((s8 *)state + 0xA) = 8;
    *(s8 *)((s8 *)state + 4) = 7;
    *(s32 *)((s8 *)state + 0x24) = 0x75834210;
}
