#include "common.h"

void *selectGetEntry(s32);
void group_set_color(void *, u8, u8, u8, s32);
void draw_palette_sprite(void *, s16, s16, void *);
void select_draw_results_table(s8);
extern u8 *gSelectState;
extern s32 gSelectPendingValue;
extern u8 stream_state[];

/* Redraws the selected entry's item when the selection index is below 4, then writes any
 * pending value (gSelectPendingValue, -1 when none) into the entry it belongs to, and
 * finishes by updating the results table for the selection. */
void refreshSelectItem(void)
{
    u8 *selItem;
    s32 pendingValue;
    s32 spriteOffset;

    if (gSelectState[0x229] < 4)
    {
        selItem = *(u8 **)((u8 *)selectGetEntry(0) + 0x28);
        group_set_color(selItem, selItem[11], selItem[12], selItem[13], 255);
        spriteOffset = (s8) gSelectState[0x229] * 5 * 8 + 0x44;
        #ifdef PORT
        draw_palette_sprite((void *)(selItem), (s16)(*(s16 *)(selItem + 6)), (s16)(*(s16 *)(selItem + 8)), (void *)((uintptr_t)*(s32 *)(stream_state + 0x32F2) + spriteOffset));
#else
        draw_palette_sprite((void *)(selItem), (s16)(*(s16 *)(selItem + 6)), (s16)(*(s16 *)(selItem + 8)), (void *)(*(s32 *)(stream_state + 0x32F2) + spriteOffset));
#endif
    }
    pendingValue = gSelectPendingValue;
    if (pendingValue != -1)
    {
        u8 *entry = *(u8 **)(stream_state + 0x325A);
        #ifdef PORT
        *(u8 *)((uintptr_t)*(s32 *)(entry + 16) + *(s16 *)(entry + 2) * 20 + 14) = pendingValue;
#else
        *(u8 *)(*(s32 *)(entry + 16) + *(s16 *)(entry + 2) * 20 + 14) = pendingValue;
#endif
        gSelectPendingValue = -1;
    }
    {
        u8 *sel = *(u8 **)(stream_state + 0x32F2);
        sel += (s8) gSelectState[0x229];
        select_draw_results_table((s8) sel[0x32]);
    }
}
