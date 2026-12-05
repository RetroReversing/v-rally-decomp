#include "common.h"

extern s8 *gSelectState;
extern char stream_state[];

void clearSelectSlots(void);
void loadMenuSlotTextures(void);
s32 recordSetByte9(s32, s32, s8);
void *selectGetEntry(u32);
void select_propagate_values(s32, u32, u32);

/* Select-screen setup: clears the slot table, fills the four slot names, and when the
 * stream's mode word at +0xE is below 2, primes the first entry before resetting the
 * screen flags in gSelectState. */
void select_init_screen(void) {
    clearSelectSlots();
    loadMenuSlotTextures();
    if (*(u16 *)(*(u8 **)(stream_state + 0x32F2) + 0xE) < 2U) {
        recordSetByte9(*(s32 *)(stream_state + 0x325A), 1, 0);
        ((s8 *)selectGetEntry(1))[0x41] = 0;
        select_propagate_values(1, 1, *(u32 *)(gSelectState + 0x14));
    }
    gSelectState[0x245] = 0;
    gSelectState[0x228] = 0;
    gSelectState[0x22B] = -1;
}
