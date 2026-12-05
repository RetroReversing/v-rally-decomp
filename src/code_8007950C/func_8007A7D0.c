#include "common.h"

typedef struct Obj { void *next; u16 id,x,y; u8 a,b,c,d,e; u8 padf; f32 sx,sy; u8 pad18[2]; u8 active; } Obj;
typedef struct { u8 pad[0x1e4]; void *p; u8 pad2[0x4f]; u8 mode; u8 pad3[0x11]; u8 flag; } State;
typedef struct { u8 pad[6]; u16 x,y; } Dim;
typedef struct { Dim *d; } DimPtr;
typedef struct { u8 pad[4]; DimPtr *p; } World;
extern State *gSelectState; extern s32 D_800D05D8;
void *textObjGet(u32);
extern void select_load_texture_pack(void);
extern s32 viewDrawShadedBarCmd(s32, void*, u16*, s32,s32,s32,s32,s32,s32);

/* Text overlay setup: makes seven text objects from the list at 0x31 active, with
 * ids 0x23E + mode*7 + i. When the flag is set, copies the mode's template object
 * into object 0x39 and draws it with the current dimension scaled by its sx/sy. */
/* Text overlay setup: makes seven text objects from the list at 0x31 active, with ids 0x23E + mode*7 + i. When the flag is set, copies the mode's template object into object 0x39 and draws it with the current dimension scaled by its sx/sy. */ void selectDrawTextOverlay(void)
{
    u16 barRect[4];
    Obj *textObj;
    Obj *overlayObj;
    u8 idx;
    World *worldPtr;

    if (!gSelectState->p) select_load_texture_pack();
    textObj = textObjGet(0x31);
    idx = 0;
    do {
        textObj->active = 1;
        textObj->id = (u16) (idx + (gSelectState->mode * 7 + 0x23e));
        textObj = textObj->next;
        idx++;
    } while ((u8) idx < 7);
    if (gSelectState->flag) {
        textObj = textObjGet(gSelectState->mode + 2);
        overlayObj = textObjGet(0x39);
        overlayObj->x = textObj->x;
        overlayObj->y = textObj->y;
        overlayObj->b = textObj->b;
        overlayObj->c = textObj->c;
        overlayObj->d = textObj->d;
        overlayObj->e = textObj->e;
        overlayObj->sx = textObj->sx;
        overlayObj->sy = textObj->sy;
        overlayObj->a = textObj->a;
        overlayObj->id = textObj->id;
        textObj = textObjGet(gSelectState->mode + 0x16);
        worldPtr = (World *) gSelectState->p;
        barRect[0] = textObj->x;
        barRect[1] = textObj->y;
        barRect[2] = (s16) ((f32) worldPtr->p->d->x * textObj->sx);
        barRect[3] = (s16) ((f32) worldPtr->p->d->y * textObj->sy);
        viewDrawShadedBarCmd(D_800D05D8, ((World *) gSelectState->p)->p->d, barRect, 0, textObj->b, textObj->c, textObj->d, textObj->e, 0);
    }
}
