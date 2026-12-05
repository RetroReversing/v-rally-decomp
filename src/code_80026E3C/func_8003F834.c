#include "common.h"

typedef void (*SpriteHook)(void *);
typedef struct { u16 h0, h2, type, width, height; u8 a, b; u32 c; u8 **pal, **image; u32 x, y; } Tex3;
typedef struct { u8 count, pad[3]; Tex3 **tex; } Pack3;
typedef struct { u8 pad0[0xE]; u16 count; u8 pad10[2]; u16 flags; u8 pad14[0xA]; u16 mode; } Screen3F;
typedef struct { u8 pad0[8]; s16 pos[2]; s16 w; s16 h; } Info3F;
typedef struct { u8 pad0[0x178]; Info3F *info; } Car3F;
typedef struct { u8 pad0[0x70]; s16 ofs; u8 pad72[0xA4 - 0x72]; Pack3 *pack; Car3F *car; } Spr3F;
extern Screen3F *gRecords;
extern Car3F *gCamera;
extern Car3F *findObjectById(s32);
void *spriteCreate(void *, s16, s16, s32, SpriteHook, s32);
extern Pack3 *getTexturePack(s32, s32);
extern void updateCarLinkState(void *);
extern void updateObjCentreOffset(void *);
extern void obj_update_timer(void *);

/* Spawns the three position sprites for each race car (one at the car, one at the
 * camera's centre, one at the camera's lower edge). Only runs in race modes (not 0 or 7).
 * Sprites are placed relative to each car's info block and the reference car gCamera,
 * and use the pack at bankBase + 0x4C. */
void spawnRacePositionSprites(void *layer, s32 bankBase)
{
  u32 carSlot;
  u32 carCount;
  s32 j;
  Car3F *car;
  s16 *carPos;
  s16 x;
  s16 y;
  Spr3F *sprite;
  Pack3 *texPack;
  if (gRecords->mode != 0 && gRecords->mode != 7)
  {
    carCount = gRecords->count;
    if (carCount != 0)
    {
    carSlot = 1;
    j = 1;
    do
    {
      car = findObjectById((carSlot - 1) * 2 + 1);
      carPos = car->info->pos;
      x = car->info->w / 2;
      y = car->info->h / 4;
      if (gRecords->count == 2 && (gRecords->flags & 1))
      {
        y += 8;
      }
      sprite = ((Spr3F *)spriteCreate(layer, carPos[0] + x, carPos[1] + y, (s16)(15), updateCarLinkState, 1));
      sprite->pack = getTexturePack(bankBase + 0x4C, 0);
      sprite->car = car;
      x = gCamera->info->w / 2;
      y = gCamera->info->h / 3;
      if (gRecords->count == 2 && (gRecords->flags & 1))
      {
        y += 12;
      }
      sprite = ((Spr3F *)spriteCreate(layer, carPos[0] + x, carPos[1] + y, (s16)(15), updateObjCentreOffset, 1));
      texPack = getTexturePack(bankBase + 0x4C, 0);
      sprite->pack = texPack;
      sprite->ofs = -(texPack->tex[0]->height >> 1);
      sprite->car = car;
      x = gCamera->info->w / 2;
      y = gCamera->info->h / 2;
      if (gRecords->count == 2 && (gRecords->flags & 1))
      {
        y += 8;
      }
      sprite = ((Spr3F *)spriteCreate(layer, carPos[0] + x, carPos[1] + y, (s16)(15), obj_update_timer, 1));
      sprite->pack = getTexturePack(bankBase + 0x4C, 0);
      sprite->car = car;
      sprite->ofs = -(sprite->pack->tex[0]->height >> 1);
      carSlot++;
      j += 2;
    } while (carSlot <= carCount);
    }
  }
}
