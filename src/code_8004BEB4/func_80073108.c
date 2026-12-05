#include "common.h"

typedef struct 
{
  unsigned char pad[6];
  u16 x;
  u16 y;
} Pt;
typedef struct 
{
  unsigned char pad[4];
  void *base;
} PtList;
extern u32 D_800A1748;
void *gfx_get_dl(void);
void gfx_set_dl(s32, void *);
void gfx_round_vtx_pos(s32);
s32 gfx_add_quad_tris(s32);
void texture_build_dl(s32, void *, s32);
void gfx_set_quad_pos(s32, s32, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void gfx_set_quad_uv(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void gfx_set_quad_colors_shared_alpha(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Draws the quad for entry idx of list, offset by (originX, originY): the quad spans from the
 * origin to the entry's x/y. Pushes a DL call to D_800A1748, then the quad, its outline and a
 * fill with colour 0x50 and alpha 0x7D. */
void drawEntryQuad(s32 ctx, s16 originX, s16 originY, PtList *pts, u8 entry)
{
  s32 entryOff;
  s32 quadId;
  void *dl;
  dl = gfx_get_dl();
  *((u32 *) dl) = 0xDE000000;
  *((void **) (((u8 *) dl) + 4)) = &D_800A1748;
  gfx_set_dl(ctx, ((u8 *) dl) + 8);
  entryOff = entry * 4;
  texture_build_dl(ctx, *((void **) (((u8 *) pts->base) + (entry * 4))), 0);
  quadId = gfx_add_quad_tris(ctx) & 0xffff;
  gfx_set_quad_pos(ctx, quadId, originX, originY, 0, (s16) (originX + ((Pt *) (*((void **) (((u8 *) pts->base) + (entry * 4)))))->x), originY, 0, (s16) (originX + ((Pt *) (
#ifdef PORT
*((void **) (((u8 *) pts->base) + entryOff))
#else
*((void **) (entryOff + (int)pts->base))
#endif
))->x), (s16) (originY + ((Pt *) (*((void **) (((u8 *) pts->base) + (entry * 4)))))->y), 0, originX, (s16) (originY + ((Pt *) (*((void **) (((u8 *) pts->base) + (entry * 4)))))->y), 0);
  gfx_set_quad_uv(ctx, quadId, 0, 0, ((Pt *) (*((void **) (((u8 *) pts->base) + (entry * 4)))))->x, 0, ((Pt *) (*((void **) (((u8 *) pts->base) + (entry * 4)))))->x, ((Pt *) (*((void **) (((u8 *) pts->base) + (entry * 4)))))->y, 0, ((Pt *) (*((void **) (((u8 *) pts->base) + (entry * 4)))))->y);
  gfx_set_quad_colors_shared_alpha(ctx, quadId, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x7d);
  gfx_round_vtx_pos(ctx);
}
