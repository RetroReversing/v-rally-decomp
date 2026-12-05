#include "common.h"

void *list_nth_node(void *, s32);
s32 viewDrawShadedBarCmd(s32, void *, s16 *, u8, s32, s32, s32, s32, s32);
extern void *gStreamList;

#define NODE_DATA(t) (*(void ***)((u8 *)*(void ***)((u8 *)(t) + 0xC) + 4))

/* Draws a sprite for the stream item with id itemId from the list at gStreamList. The sprite sits
 * at (x, y) and its size comes from the item's w/h scaled by scale. */
void drawStreamItemSprite(s32 drawCtx, u16 itemId, s16 x, s16 y, f32 scale, u8 alpha, u16 colour) {
    s16 spriteRect[4];
    void *itemNode;
    u8 alphaByte;
    s32 colourByte;
    alphaByte = alpha;
    colourByte = colour;
    itemNode = list_nth_node(gStreamList, itemId);
    if (itemNode != NULL) {
        spriteRect[0] = x;
        spriteRect[1] = y;
        spriteRect[2] = (s16)(s32)((f32)*(u16 *)((u8 *)*NODE_DATA(itemNode) + 6) * scale);
        spriteRect[3] = (s16)(s32)((f32)*(u16 *)((u8 *)*NODE_DATA(itemNode) + 8) * scale);
        viewDrawShadedBarCmd(drawCtx, *NODE_DATA(itemNode), spriteRect, alphaByte, colourByte & 0xFF, colourByte & 0xFF, colourByte & 0xFF, colourByte & 0xFF, 0);
    }
}
