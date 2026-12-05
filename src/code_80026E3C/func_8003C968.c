#include "common.h"

typedef void (*SpriteHook)(void *);
typedef struct Ent { u8 pad[8]; s16 x; s16 y; s16 w; s16 h; } Ent;
typedef struct Obj { u8 pad[0xC]; s32 type; u8 pad2[0x178 - 0x10]; Ent *ent; } Obj;
typedef struct Mgr { u8 pad[0xE]; u16 mode; u8 pad2[2]; u16 flags; } Mgr;
typedef struct Spr { u8 pad[0x78]; s16 frame; u8 pad2[0xA4 - 0x7A]; void *tex; } Spr;
extern Obj *gCamera;
extern Mgr *gRecords;
extern void updateRacePlaceHud(void *);
Obj *findObjectById(s32);
void *spriteCreate(void *, s16, s16, s32, SpriteHook, s32);
void *getTexturePack(s32, s32);

/* Adds the two HUD marker sprites for slot 'slot' to the list 'sprite_list',
 * placed by the record mode: a pair beside the slot in mode 1, a pair under
 * the slot in mode 2 (or beside it when the record has no flag bit set). */
void addSlotMarkerSprites(void *sprite_list, s32 tex_table, u16 slot)
{
  Obj *markerObj;
  Ent *markerEnt;
  Mgr *recHud;
  Spr *sprite;
  s32 x, y, w, h;
  s32 leftX, topY;
  u32 rightX;
  u16 mode;

  markerObj = findObjectById(((slot - 1) * 2) | 1);
  markerEnt = markerObj->ent;
  gCamera = markerObj;
  recHud = gRecords;
  x = markerEnt->x;
  y = markerEnt->y;
  w = markerEnt->w;
  mode = recHud->mode;
  leftX = x + 0x14;
  topY = y + 6;
  rightX = w - 0x10;
  h = markerEnt->h;
  switch (mode)
  {
    case 1:
      sprite = ((Spr *)spriteCreate(sprite_list, w - 0x2D, y + 0x1A, (s16)(2), updateRacePlaceHud, 0));
      sprite->tex = getTexturePack(tex_table + 0x4C, 0);
      sprite->frame = 0;
      sprite = ((Spr *)spriteCreate(sprite_list, rightX + 0xFFEA, y + 0x1A, (s16)(2), updateRacePlaceHud, 0));
      sprite->tex = getTexturePack(tex_table + 0x4C, 0);
      sprite->frame = 1;
      break;
    case 2:
      if (recHud->flags & 1)
      {
        sprite = ((Spr *)spriteCreate(sprite_list, w + 8, topY, (s16)(2), updateRacePlaceHud, 0));
        sprite->tex = getTexturePack(tex_table + 0x4C, 0);
        sprite->frame = 0;
        sprite = ((Spr *)spriteCreate(sprite_list, w + 0xF, topY, (s16)(2), updateRacePlaceHud, 0));
        sprite->tex = getTexturePack(tex_table + 0x4C, 0);
        sprite->frame = 1;
      }
      else
      {
        if (markerObj->type == 3)
        {
          leftX = x + 6;
        }
        sprite = ((Spr *)spriteCreate(sprite_list, leftX + 0x1A, h - 0x12, (s16)(2), updateRacePlaceHud, 0));
        sprite->tex = getTexturePack(tex_table + 0x4C, 0);
        sprite->frame = 0;
        sprite = ((Spr *)spriteCreate(sprite_list, leftX + 0x21, h - 0x12, (s16)(2), updateRacePlaceHud, 0));
        sprite->tex = getTexturePack(tex_table + 0x4C, 0);
        sprite->frame = 1;
      }
      break;
  }
}
