#include "common.h"

#define halfX sv[0]
#define halfZ sv[2]
u16 dlReserveVertices();
void gfx_set_quad_pos();
void gfx_set_quad_uv();
typedef struct
{
  u8 pad[0x14];
  u32 *p;
} GfxCtx;
typedef struct
{
  u8 pad[2];
  u16 w;
  u16 h;
  s16 x;
  s16 y;
  s16 z;
} Rect3;

/* Emits one textured quad for the sprite rect (an object at obj's scale):
 * builds its four corner vertices in the vertex buffer, sets the texture, then
 * writes two F3DEX triangle words into the display list in ctx, and a
 * texture-reset word. Returns the vertex slot used. */
s32 spriteBuildDl(GfxCtx *ctx, u8 *obj, Rect3 *rect, u16 px, u16 py)
{
  f32 sv[3];
  s32 vtxBase;
  u32 quadIdx;
  halfX = ((*((f32 *) (obj + 0x110))) * ((f32) rect->w)) * 0.5f;
  halfZ = ((*((f32 *) (obj + 0x118))) * ((f32) rect->w)) * 0.5f;
  vtxBase = dlReserveVertices(ctx, 4) & 0xFFFF;
  gfx_set_quad_pos(ctx, vtxBase, (s16) ((s32) (((f32) rect->x) - halfX)), rect->y, (s16) ((s32) (((f32) rect->z) - halfZ)), (s16) ((s32) (((f32) rect->x) - halfX)), (s16) (rect->y - rect->h), (s16) ((s32) (((f32) rect->z) - halfZ)), (s16) ((s32) (((f32) rect->x) + halfX)), (s16) (rect->y - rect->h), (s16) ((s32) (((f32) rect->z) + halfZ)), (s16) ((s32) (((f32) rect->x) + halfX)), rect->y, (s16) ((s32) (((f32) rect->z) + halfZ)));
  gfx_set_quad_uv(ctx, vtxBase, px, py, px, 0, 0, 0, 0, py);
  {
    u32 *dlPtr = ctx->p;
    quadIdx = vtxBase & 0x1F;
    ctx->p = dlPtr + 2;
    dlPtr[0] = ((((quadIdx * 2) & 0xFF) << 16) | ((((quadIdx + 1) * 2) & 0xFF) << 8) | (((quadIdx + 2) * 2) & 0xFF)) | (7 << 24);
    dlPtr[1] = (((quadIdx * 2) & 0xFF) << 16) | ((((quadIdx + 2) * 2) & 0xFF) << 8) | (((quadIdx + 3) * 2) & 0xFF);
  }
  {
    u32 *dlPtr = ctx->p;
    ctx->p = dlPtr + 2;
    dlPtr[0] = 0xE7000000;
    dlPtr[1] = 0;
  }
  return vtxBase;
}
