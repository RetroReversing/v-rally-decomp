#include "common.h"

void *list_nth_node(s32, s32);
s32 viewDrawShadedBarCmd(s32, void *, s16 *, u8, s32, s32, s32, s32, s32);
extern s32 gStreamList;

/* Looks up object `id` in the table, then queues a draw with its scaled x/y extents.
 * The two f32 scales are applied to the object's stored width and height. */
/* Looks up stream item `itemIndex`, then queues a shaded bar draw at (posX, posY) sized by the item's stored width and height times the two scales. */ void drawStreamItemBar(s32 cmdCtx, s32 itemIndex, s16 posX, s16 posY, f32 scaleW, f32 scaleH, u8 colorA, u8 colorB) {
    s16 rect[4];
    void *item;

    item = list_nth_node(gStreamList, itemIndex & 0xFFFF);
    if (item != NULL) {
        rect[0] = posX;
        rect[1] = posY;
        rect[2] = (s16)(s32)((f32)*(u16 *)(*(char **)(*(char **)(*(char **)((char *)item + 0xC) + 4)) + 6) * scaleW);
        rect[3] = (s16)(s32)((f32)*(u16 *)(*(char **)(*(char **)(*(char **)((char *)item + 0xC) + 4)) + 8) * scaleH);
        viewDrawShadedBarCmd(cmdCtx, *(void **)(*(char **)(*(char **)((char *)item + 0xC) + 4)), rect, colorA, colorB, colorB, colorB, colorB, 0);
    }
}
