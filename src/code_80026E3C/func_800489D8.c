#include "common.h"

extern u8 gOrderState[];
extern u8 stream_state[];
s32 fillScreenRect(void *, void *, void *);
s32 drawEntrySlot(void *, s32);

#define CD6_178 (*(u8 **)(*(u8 **)(stream_state + 0x7CD6) + 0x178))

/* Draws the highlight box around the current view when the active screen is type 5, otherwise runs
 * drawEntrySlot over the linked list of entries, numbering them from 1. */
/* Draws the highlight box around the current view when the active screen is type 5, otherwise calls drawEntrySlot for each entry in the order list, numbering them from 1. */ void drawScreenHighlight(void)
{
    u16 rect[4];
    u8 rgb[3];
    u8 *entry;
    s32 slotNum;

    if (*(u16 *)(*(u8 **)(stream_state + 0x7E6E) + 4) == 5) {
        rect[0] = *(u16 *)(CD6_178 + 8);
        rect[1] = *(u16 *)(CD6_178 + 0xA);
        rect[2] = *(u16 *)(CD6_178 + 0xC);
        rect[3] = *(u16 *)(CD6_178 + 0xE);
        if (*(u16 *)(*(u8 **)(stream_state + 0x32F2) + 0xE) == 2 && (*(u16 *)(*(u8 **)(stream_state + 0x32F2) + 0x12) & 1)) {
            rect[0] += 0x20;
            rect[2] -= 0x20;
        }
        rgb[0] = 0xCC;
        rgb[1] = 0xCC;
        rgb[2] = 0xCC;
        fillScreenRect(CD6_178, rect, rgb);
        return;
    }
    entry = *(u8 **)(*(u8 **)(gOrderState + 0x6D94));
    if (entry != NULL) {
        slotNum = 1;
        do {
            drawEntrySlot(entry, slotNum & 0xFF);
            entry = *(u8 **)(entry + 4);
            slotNum++;
        } while (entry != NULL);
    }
}
