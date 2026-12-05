#include "common.h"

extern void copy_item_label(void *, void *);
typedef struct { u8 b[8]; } Buf8;

extern u8 *gSceneSlot0;
extern f32 D_8009BB94, D_8009BB98, D_8009BB9C, D_8009BBA0;
extern u16 D_8009FF88, D_8009FF8A, D_8009FF8C, D_8009FF8E;
extern u16 D_8009FF90, D_8009FF92, D_8009FF94, D_8009FF96;
extern u16 D_8009FF98, D_8009FF9A;
extern char D_800A4C60[], D_800A4C68[], D_800A4C74[], D_800A4C7C[], D_800A4C88[];
extern void *gCamera;

/* Creates the five select-screen menu objects. Each takes its position pair from
 * D_8009FF88..D_8009FF9A and its label from D_800A4Cxx, and gets a layout type at +12.
 * The first object reads its rect from gSceneSlot0; the second uses the 250/2000 range
 * pair. The camera object is stored in gCamera. */
void selectCreateMenuObjects(void) {
    s32 layout;
    void *menuObj;
    u16 slotId;
    u16 rectX, rectY, rectW, rectH;
    u8 rect[8];

    layout = 2;
    slotId = (u16)layout;
    rectX = *(u16 *)(gSceneSlot0 + 0);
    rectY = *(u16 *)(gSceneSlot0 + 2);
    rectW = *(u16 *)(gSceneSlot0 + 4);
    rectH = *(u16 *)(gSceneSlot0 + 6);
    *(u16 *)(rect + 0) = rectX;
    *(u16 *)(rect + 2) = rectY;
    *(u16 *)(rect + 4) = rectW;
    *(u16 *)(rect + 6) = rectH;
    *(Buf8 *)&rect[0] = *(Buf8 *)gSceneSlot0;

    menuObj = createMenuObject(rect, 5, D_8009FF88, D_8009FF8A, slotId);
    copy_item_label(menuObj, D_800A4C68);
    {
        u8 *p;
        p = gSceneSlot0;
        *(s32 *)((u8 *)menuObj + 12) = 0;
        *(Buf8 *)&rect[0] = *(Buf8 *)p;
    }
    menuObj = createMenuObject(rect, 2, D_8009FF94, D_8009FF96, slotId);
    copy_item_label(menuObj, D_800A4C74);
    *(s32 *)((u8 *)menuObj + 12) = 3;
    *(f32 *)((u8 *)menuObj + 0x18C) = 250.0f;
    *(f32 *)((u8 *)menuObj + 0x190) = 2000.0f;
    D_8009BB94 = 250.0f;
    D_8009BB9C = 2000.0f;
    D_8009BB98 = 250.0f;
    D_8009BBA0 = 2000.0f;

    menuObj = createMenuObject(rect, 2, D_8009FF8C, D_8009FF8E, slotId);
    copy_item_label(menuObj, D_800A4C7C);
    *(s32 *)((u8 *)menuObj + 12) = 1;

    gCamera = menuObj;
    menuObj = createMenuObject(rect, 5, D_8009FF90, D_8009FF92, slotId);
    copy_item_label(menuObj, D_800A4C88);
    *(s32 *)((u8 *)menuObj + 12) = layout;

    menuObj = createMenuObject(rect, 2, D_8009FF98, D_8009FF9A, slotId);
    copy_item_label(menuObj, D_800A4C60);
    *(s32 *)((u8 *)menuObj + 12) = 4;
}
