#include "common.h"

typedef void (*SpriteHook)(void *);
typedef struct Pos {
    u8 pad00[8];
    s16 x8;
    s16 xA;
    s16 xC;
    s16 xE;
} Pos;
typedef struct Obj {
    u8 pad00[0xC];
    s32 type;
    u8 pad10[0x178 - 0x10];
    Pos *pos;
} Obj;
typedef struct Widget {
    u8 pad00[0x7A];
    s16 kind;
    u8 pad7C[0x90 - 0x7C];
    u8 r, g, b, a;
    u8 pad94[0xA4 - 0x94];
    s32 text;
    Obj *obj;
} Widget;
typedef struct Game {
    u8 pad00[0xE];
    u16 mode;
    u8 pad10[2];
    u16 opts;
    u8 pad14[0x1E - 0x14];
    u16 state;
} Game;
extern Game *gRecords;
extern Obj *gCamera;
extern void markerUpdateColor(void *);
extern void widgetRefreshFields(void *);
extern void widgetRefreshSelection(void *);
extern s32 getTexturePack(s32, s32);
void *spriteCreate(void *, s16, s16, s32, SpriteHook, s32);

/* Adds the record-screen widgets next to the camera object. Mode 1 adds four numbered rows.
 * Mode 2 adds a highlighted row and a plain row, shifted left unless the opts flag says otherwise. */
void recordMenuAddRows(void *parent, s32 msgBase)
{
    Obj *camera;
    Pos *camPos;
    Widget *widget;
    u32 row;
    s32 camX;
    s32 camY;
    s32 colX;

    camera = gCamera;
    camPos = camera->pos;
    camX = camPos->x8;
    camY = camPos->xA + 6;
    colX = camX + 0x14;
    switch (gRecords->mode) {
    case 1:
        if (gRecords->state != 0) {
            for (row = 0; row < 4; row++) {
                widget = ((Widget *)spriteCreate(parent, colX, camY + row * 0xB, (u16)(5), markerUpdateColor, 1));
                widget->text = getTexturePack(msgBase + 0x4C, 0);
                widget->kind = row + 1;
                widget->obj = gCamera;
            }
        }
        break;
    case 2:
        if (gRecords->state != 0) {
            if (!(gRecords->opts & 1)) {
                if (camera->type == 3) {
                    colX = camX + 6;
                }
            } else {
                colX = camX;
            }
            widget = ((Widget *)spriteCreate(parent, colX, camY + 0xA, (u16)(5), widgetRefreshFields, 1));
            widget->text = getTexturePack(msgBase + 0x4C, 0);
            widget->obj = gCamera;
            widget->r = 0xFE;
            widget->g = 0xD5;
            widget->b = 0x1E;
            widget->a = 0xFF;
            widget = ((Widget *)spriteCreate(parent, colX, camY, (u16)(5), widgetRefreshSelection, 1));
            widget->text = getTexturePack(msgBase + 0x4C, 0);
            widget->obj = gCamera;
        }
        break;
    }
}
