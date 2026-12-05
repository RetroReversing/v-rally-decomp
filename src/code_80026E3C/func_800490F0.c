#include "common.h"

extern s8 D_800B5AF0;
extern s8 D_800B5AF1;
extern s8 D_800B5AF2;
extern u8 D_800B5AF3;
extern u16 gFillRectA;
extern u16 D_800C359A;
extern u16 D_800C359C;
extern u16 D_800C359E;
extern u16 gFillRectB;
extern u16 D_800B7076;
extern u16 D_800B7078;
extern u16 D_800B707A;
extern s32 gCamera;
s32 gfx_draw_fill_rect();
s32 findObjectById();

/* Stores the object's four bounds (fields +8, +A, +C, +E) in two rectangle sets, one inset by 0x20,
 * clears the shade bytes, looks up the object by id and draws both fills. */
/* Copies the object's bounds into two fill rectangles (the second inset by 0x20), clears the shade bytes, looks up the object by id, and draws both fills. */ void drawObjectFillRects(void *object, s32 objId) {
    s8 *fillShade;
    u16 *rectB;
    u16 *rectA;
    u16 top;

    fillShade = &D_800B5AF0;
    *fillShade = 0;
    D_800B5AF1 = 0;
    D_800B5AF2 = 0;
    D_800B5AF3 = 0xFF;
    rectA = &gFillRectA;
    *rectA = *(u16 *)((char *)object + 8);
    top = *(u16 *)((char *)object + 0xA);
    D_800C359C = 0x20;
    D_800C359A = top;
    D_800C359E = *(u16 *)((char *)object + 0xE);
    rectB = &gFillRectB;
    *rectB = *(u16 *)((char *)object + 0xC) - 0x20;
    D_800B7076 = *(u16 *)((char *)object + 0xA);
    D_800B7078 = *(u16 *)((char *)object + 0xC);
    D_800B707A = *(u16 *)((char *)object + 0xE);
    gCamera = findObjectById(((objId & 0xFFFF) * 2) | 1);
    gfx_draw_fill_rect(object, rectA, fillShade);
    gfx_draw_fill_rect(object, rectB, fillShade);
}
