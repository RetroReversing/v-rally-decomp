#include "common.h"

s32 obj_get_owner(void *);
void dlAppendFillRect(void *, s32, u16 *, u8 *);
void gfx_clear_zbuffer_rect(void *, s32, u16 *);

/* Draws the fill rect for obj (its colour is at offset 0x10) if fillRect is set, and clears
 * the z-buffer rect zRect for obj if it is set. Each rect is four u16 words: x, y, w, h. */
/* Draws the object's fill rect (colour at 0x10) if fillRect is set, and clears the z-buffer rect if zRect is set. */ void drawObjectFillAndZRects(void *obj, void *fillRect, void *zRect) {
    u16 rectXYWH[4];
    u8 fillColor[4];
    s32 owner;

    if (fillRect != NULL) {
        owner = obj_get_owner(fillRect);
        rectXYWH[0] = ((u16 *)fillRect)[0];
        rectXYWH[1] = ((u16 *)fillRect)[1];
        rectXYWH[2] = ((u16 *)fillRect)[2];
        rectXYWH[3] = ((u16 *)fillRect)[3];
        fillColor[0] = ((u8 *)obj)[0x10];
        fillColor[1] = ((u8 *)obj)[0x11];
        fillColor[2] = ((u8 *)obj)[0x12];
        fillColor[3] = ((u8 *)obj)[0x13];
        dlAppendFillRect(obj, owner, rectXYWH, fillColor);
    }
    if (zRect != NULL) {
        owner = obj_get_owner(zRect);
        rectXYWH[0] = ((u16 *)zRect)[0];
        rectXYWH[1] = ((u16 *)zRect)[1];
        rectXYWH[2] = ((u16 *)zRect)[2];
        rectXYWH[3] = ((u16 *)zRect)[3];
        gfx_clear_zbuffer_rect(obj, owner, rectXYWH);
    }
}
