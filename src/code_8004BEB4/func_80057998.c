#include "common.h"

s32 text_load_and_parse(void *, void *);
void *poolAlloc(s32, s32);
s32 input_get_buttons(s32);
extern u8 D_800A13C0[];
extern u8 *gSelectState;
extern u8 D_800A5230[];

/* Allocates the 0x2C0-byte select state and zeroes its fields. Only the fields
   that start out non-zero are set to other values: byte 0x246 = 1, byte 0x22B = -1,
   byte 0x2BC = 3 and halfword 0x222 = -1. The 0x184 table gets 4 zeroed words.
   Byte 0x248 is set from the input flags of input_get_buttons(0). Then it is published
   as gSelectState and the associated data is loaded. */
/* Allocates and initialises the select state, publishes it as gSelectState, and loads its menu data (MMAINMENU.INI) via text_load_and_parse. */ void initSelectState(void)
{
    u8 *selState;
    u8 i;

    selState = poolAlloc(1, 0x2C0);
    i = 0;
    *(s8 *)(selState + 0x246) = 1;
    *(s8 *)(selState + 0x22B) = -1;
    *(s32 *)(selState + 0x8) = 0;
    *(void **)(selState + 0x0) = NULL;
    *(void **)(selState + 0x4) = NULL;
    *(s32 *)(selState + 0x14) = 0;
    *(void **)(selState + 0xC) = NULL;
    *(void **)(selState + 0x10) = NULL;
    *(s32 *)(selState + 0x20) = 0;
    *(void **)(selState + 0x18) = NULL;
    *(void **)(selState + 0x1C) = NULL;
    *(s32 *)(selState + 0x2C) = 0;
    *(void **)(selState + 0x24) = NULL;
    *(void **)(selState + 0x28) = NULL;
    *(s8 *)(selState + 0x234) = 0;
    *(s8 *)(selState + 0x232) = 0;
    *(s8 *)(selState + 0x233) = 0;
    *(s8 *)(selState + 0x22C) = 0;
    *(s8 *)(selState + 0x22D) = 0;
    *(s32 *)(selState + 0x288) = 0;
    *(s32 *)(selState + 0x28C) = 0;
    *(s32 *)(selState + 0x290) = 0;
    *(s32 *)(selState + 0x294) = 0;
    *(s8 *)(selState + 0x247) = 0;
    *(s8 *)(selState + 0x228) = 0;
    *(s8 *)(selState + 0x2BC) = 3;
    *(s8 *)(selState + 0x24D) = 0;
    *(s8 *)(selState + 0x24E) = 0;
    do {
        *(s32 *)(selState + (i * 4) + 0x184) = 0;
        i++;
    } while (i < 4);
    *(s16 *)(selState + 0x222) = -1;
    if (input_get_buttons(0) & 0x2020) {
        *(s8 *)(selState + 0x248) = 1;
    } else {
        *(s8 *)(selState + 0x248) = 0;
    }
    gSelectState = selState;
    text_load_and_parse(D_800A13C0, D_800A5230);
}
