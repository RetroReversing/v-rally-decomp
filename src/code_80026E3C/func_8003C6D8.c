#include "common.h"

typedef void (*SpriteHook)(void *);
s32 getTexturePack();
void *spriteCreate(void *, s16, s16, s32, SpriteHook, s32);
void *findObjectById();
void spriteCopyModeFromState(void *);
extern void *gCamera;
extern char *gRecords;

/* Spawns the sprite(s) for the record screen, positioned from the camera's view rect.
 * The mode in gRecords[0xE] picks the layout: 1 = one sprite, 2 = a new camera view
 * with a sprite offset by its bonus, anything else does nothing. */
void spawnRecordSprites(void *ctx, s32 slot, s32 arg2)
{
  s32 spriteId;
  char *record;
  s16 baseX;
  s16 baseY;
  s32 bonusX;
  s32 spriteX;
  s32 spriteY;
  char *sprite;
  s32 *camFlag;
  void *cam;
  void *camera;
  s32 texPack;
  u16 flags;
  record = *((char **) (((char *) gCamera) + 0x178));
  baseX = *((s16 *) (record + 0x8));
  baseY = *((s16 *) (record + 0xA));
  spriteX = baseX + (*((s16 *) (record + 0xC)));
  spriteY = baseY + (*((s16 *) (record + 0xE)));
  switch (*((u16 *) (gRecords + 0xE)))
  {
    case 1:
      sprite = (char *) spriteCreate(ctx, (s16) (spriteX - 0x26), (s16) (spriteY - 0x22), 3, spriteCopyModeFromState, 0);
      texPack = (spriteId = getTexturePack(slot + 0x4C, 0));
      camera = gCamera;
      *((s32 *) (sprite + 0xA4)) = texPack;
      break;

    case 2:
      cam = findObjectById(((arg2 - 1) * 2) | 1, baseX, baseY, arg2);
      bonusX = 0;
      flags = *((u16 *) (gRecords + 0x12));
      gCamera = cam;
      if (!(flags & 1))
    {
      camFlag = (s32 *) (((char *) cam) + 0xC);
      spriteX -= 0x10;
      bonusX = (-((*camFlag) == 1)) & 0x14;
    }
      sprite = (char *) spriteCreate(ctx, (s16) ((spriteX + 0xFFEEU) + bonusX), (s16) (spriteY - 0x1A), 3, spriteCopyModeFromState, 0);
      texPack = getTexturePack(slot + 0x4C, 0);
      camera = gCamera;
      *((s32 *) (sprite + 0xA4)) = texPack;
      *((s16 *) (sprite + 0x98)) = 0x600;
      *((s16 *) (sprite + 0x9A)) = 0x600;
      break;

    default:
      return;

  }

  *((void **) (sprite + 0xA8)) = camera;
}
