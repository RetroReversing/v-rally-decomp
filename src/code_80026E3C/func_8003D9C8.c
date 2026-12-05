#include "common.h"

typedef void (*SpriteHook)(void *);
typedef struct Pos
{
  u8 pad00[8];
  s16 f8;
  s16 fA;
  s16 fC;
  s16 fE;
} Pos;
typedef struct Obj
{
  u8 pad00[0xC];
  s32 type;
  u8 pad10[0x178 - 0x10];
  Pos *pos;
} Obj;
typedef struct Widget
{
  u8 pad00[0x76];
  s16 id;
  u8 pad78[0x90 - 0x78];
  u8 col[4];
  u8 pad94[0xA4 - 0x94];
  s32 text;
  Obj *obj;
} Widget;
typedef struct Game
{
  u8 pad00[0xE];
  u16 mode;
  u8 pad10[2];
  u16 opts;
  u8 pad14[0x1E - 0x14];
  u16 state;
} Game;
extern Game *gRecords;
extern Obj *gCamera;
extern void hud_update_digit(void *);
extern void carUpdateHudColor(void *);
extern void timer_refresh_display(void *);
extern void widgetRefreshStatus(void *);
extern void objSyncNeighborTimer(void *);
extern void applyPendingItemState(void *);
extern void spawnSpriteRow(void *, s32, s32, SpriteHook, s32, u16, u8 *);
extern s32 getTexturePack(s32, s32);
void *spriteCreate(void *, s16, s16, s32, SpriteHook, s32);
static __inline__ s32 make_label(void *a, s32 x, s32 y, SpriteHook cb, s32 text, s32 count) { count--; spawnSpriteRow(a,x,y,cb,text,count,0); return count; }
/* Builds the HUD label and value widgets for the camera object's slot row. Mode 1 is
   the standings column (one row, or three rows while racing); mode 2 is the
   timing panel. Positions come from the object's Pos block. */
void hudBuildSlotRow(void *parent, s32 textBase, s32 slot)
{
  Obj *cam = gCamera;
  Game *rec = gRecords;
  Pos *camPos = cam->pos;
  u16 rowIdx = 0;
  s32 count = slot;
  s32 top = camPos->fA;
  s32 left = camPos->f8;
  s32 height = camPos->fE;
  s32 rowY = top + 6;
  u16 rowStep;
  s32 labelX;
  s32 labelY;
  s32 valueX;
  s32 textKey;
  Widget *widget;
  Obj *owner;
  s32 baseX;
  switch (rec->mode)
  {
    case 1:
      if (rec->state == 0)
    {
      s32 y;
      slot = make_label(parent, left + 0x4D, (y = top + height - 0x12), hud_update_digit, textBase, slot);
      rowY = (s16)y;
      widget = ((Widget *)spriteCreate(parent, gCamera->pos->f8 + 0x44, rowY, (s16)(2), carUpdateHudColor, 0));
      widget->text = getTexturePack(textBase + 0x4C, 0);
      widget->id = slot;
      widget->obj = gCamera;
    }
    else
    {
      rowStep = 11;
      rowIdx = 2;
      do
      {
        spawnSpriteRow(parent, gCamera->pos->f8 + 0x5F, rowY + rowStep, hud_update_digit, textBase, rowIdx, 0);
        widget = ((Widget *)spriteCreate(parent, gCamera->pos->f8 + 0x56, rowStep + rowY, (s16)(2), carUpdateHudColor, 0));
        widget->text = getTexturePack(textBase + 0x4C, 0);
        rowStep += 11;
        widget->id = rowIdx;
        rowIdx++;
        widget->obj = gCamera;
      }
      while (rowIdx < 5);
    }
      break;

    case 2:
      baseX = left;
      if (!(rec->opts & 1))
    {
      baseX = baseX + 0x16;
      if (cam->type == 3)
      {
        baseX = baseX - 0xE;
      }
    }
      if (gRecords->state == 0)
    {
      s32 y;
      camPos = gCamera->pos;
      y = camPos->fA;
      y += camPos->fE;
      y -= 0x12;
      slot = make_label(parent, baseX + 0x39, y, hud_update_digit, textBase, count);
      rowY = (s16)y;
      widget = ((Widget *)spriteCreate(parent, baseX + 0x2E, rowY, (s16)(2), carUpdateHudColor, 0));
      widget->text = getTexturePack(textBase + 0x4C, 0);
      widget->id = slot;
      widget->obj = gCamera;
    }
    else
    {
      labelX = baseX + 0x31;
      labelY = rowY + 10;
      spawnSpriteRow(parent, labelX, labelY, timer_refresh_display, textBase, rowIdx, 0);
      valueX = (s16) (baseX + 0x28);
      widget = ((Widget *)spriteCreate(parent, valueX, labelY, (s16)(2), widgetRefreshStatus, 0));
      textKey = textBase + 0x4C;
      widget->text = getTexturePack(textKey, 0);
      owner = gCamera;
      widget->col[0] = 0xFE;
      widget->col[1] = 0xD5;
      widget->col[2] = 0x1E;
      widget->col[3] = 0xFF;
      widget->obj = owner;
      spawnSpriteRow(parent, labelX, rowY, objSyncNeighborTimer, textBase, rowIdx, 0);
      widget = ((Widget *)spriteCreate(parent, valueX, rowY, (s16)(2), applyPendingItemState, 0));
      widget->text = getTexturePack(textKey, 0);
      widget->obj = gCamera;
    }
      break;

  }

}
