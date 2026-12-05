#include "common.h"

extern char gOrderState[];
extern char stream_state[];
void *rectSetCreate();
s32 rectSetSetItemPos();
void rectSetSetScale(void *, f32, f32, f32);
void fontSetColor(void *, s32, s32, s32, u8);

/* Sets up a HUD object: stores the stream's id and creates its rect set (at +0x40),
 * sets it to white with full alpha, then fills 12 pairs of 16-bit positions (x from 0x20
 * in steps of 8, y from -0x140) and sets the value at +0x3C from the gOrderState block
 * (0 unless it is 1). Marks the object active (+0x48 = 1). */
/* Sets up a HUD object: stores the stream id, creates its rect set, sets white full-alpha colour and 12 item positions, and marks it active. */ void initHudObject(char *hudObj) {
    s32 itemX;
    s32 itemY;
    u32 itemIndex;

    *(s32 *)(hudObj + 0x44) = *(s32 *)(stream_state + 0x103BA);
    *(void **)(hudObj + 0x40) = rectSetCreate(*(s32 *)(stream_state + 0x103BA));
    rectSetSetScale(*(void **)(hudObj + 0x40), 1.0f, 1.0f, 1.0f);
    fontSetColor((void *)(*(void **)(hudObj + 0x40)), (s32)(0xFF), (s32)(0xFF), (s32)(0xFF), (u8)(0xFF));
    rectSetSetItemPos(*(void **)(hudObj + 0x40), 0x80, 0x30);
    itemIndex = 0;
    itemY = -0x140;
    itemX = 0x20;
    do {
        *(s16 *)(hudObj + 0xC + itemIndex * 2) = itemX;
        itemX += 8;
        *(s16 *)(hudObj + 0x24 + itemIndex * 2) = itemY;
        itemIndex++;
    } while (itemIndex < 0xC);
    if (*(s32 *)(gOrderState + 0x8030) != 1) {
        *(s32 *)(hudObj + 0x3C) = 0;
    } else {
        *(s32 *)(hudObj + 0x3C) = *(s32 *)(gOrderState + 0x8030);
    }
    *(s32 *)(hudObj + 0x48) = 1;
}
