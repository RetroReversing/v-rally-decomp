#include "common.h"

typedef struct SpriteRec
{
  u8 pad00[4];
  s16 x;
  s16 y;
  s16 z;
  u8 pad0A[0x14 - 0xA];
  u16 scale;
  u16 height;
} SpriteRec;
typedef struct SpriteScale
{
  u8 pad00[0x110];
  f32 width;
  u8 pad114[4];
  f32 depth;
} SpriteScale;
typedef struct SpriteCtx
{
  u8 pad00[0x14];
  void *dl;
} SpriteCtx;

s32 dlReserveVertices();
s32 gfx_set_quad_pos();

/* Emits one textured sprite quad: half-sizes it from the scale's width/depth and
 * the sprite's scale, reserves four vertices, writes the corners with
 * gfx_set_quad_pos, then appends the two triangle words to the display list.
 * Returns the vertex tile index. */
s32 drawSpriteQuad(void *ctx_arg, void *scale_arg, void *sprite_arg)
{
  SpriteCtx *ctx = ctx_arg;
  SpriteScale *scale = scale_arg;
  SpriteRec *sprite = sprite_arg;
  SpriteRec *sprite_copy;
  f32 halfSize[3];
  s32 tile;
  s16 zMin;
  void *dl;
  s32 slot;
  s32 slotShifted;
  s32 vertexCount;

  halfSize[0] = ((scale->width) * ((f32) (sprite->scale))) * 0.5f;
  vertexCount = 4;
  halfSize[2] = ((scale->depth) * ((f32) (sprite->scale))) * 0.5f;
  halfSize[1] = (f32) (sprite->height);
  tile = dlReserveVertices(ctx, vertexCount);
  tile = tile & 0xffff;
  scale_arg = scale_arg;
  sprite_copy = sprite;
  zMin = (s16) ((s32) (((f32) (sprite->z)) - halfSize[2]));
  gfx_set_quad_pos(ctx, tile, (s16) ((s32) (((f32) (sprite->x)) - halfSize[0])), sprite->y, (s32) zMin, (s32) ((s16) ((s32) (((f32) (sprite->x)) - halfSize[0]))), (s32) ((s16) (((u16) (sprite->y)) - (sprite->height))), (s32) ((s16) ((s32) (((f32) (sprite->z)) - halfSize[2]))), (s32) ((s16) ((s32) (((f32) (sprite->x)) + halfSize[0]))), (s32) ((s16) (((u16) (sprite->y)) - (sprite->height))), (s32) ((s16) ((s32) (((f32) (sprite->z)) + halfSize[2]))), (s32) ((s16) ((s32) (((f32) (sprite->x)) + halfSize[0]))), sprite->y, (s32) ((s16) ((s32) (((f32) (sprite_copy->z)) + halfSize[2]))));
  dl = ctx->dl;
  slot = tile & 31;
  slotShifted = slot << 17;
  ctx->dl = dl + 8;
  *((s32 *) dl) = ((slotShifted | ((slot + 1) << 9)) | ((u8)((slot + 2) * 2))) | 0x07000000;
  *((s32 *) (((char *) dl) + 4)) = (slotShifted | (((u8)((slot + 2) * 2)) << 8)) | ((slot + 3) * 2);
  return tile;
}
