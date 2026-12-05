#include "common.h"

typedef struct 
{
  u32 w0;
#ifdef PORT
  uintptr_t w1;
#else
  u32 w1;
#endif
} Gfx;
typedef struct Obj
{
  s32 x;
  s32 y;
  s32 z;
  s16 v0[3];
  s16 v2[3];
  s16 v1[3];
  s16 pad;
  s32 flags;
} Obj;
typedef struct Xform
{
  f32 mat[4][4];
  u16 origin[3];
  s32 offset[3];
} Xform;
typedef struct Size
{
  u8 pad[6];
  u16 w;
  u16 h;
} Size;
#ifdef PORT
int abs(int);
#endif
Gfx *gfx_get_dl(void *);
void gfx_set_dl(void *, Gfx *);
void gfx_push_mtx(void *, s32);
void gfx_set_quad_pos(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 dlAddColourQuad(void *, s32);
void gfx_set_quad_color(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void texture_build_dl(void *, void *, s32);
void gfx_set_quad_uv(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 objBuildWorldMatrix(s32, void *, Xform *);
s32 mtx_pool_alloc(void);
void guMtxIdentF(void *);
extern u8 gTrackDlNormal[];
extern u8 gTrackDlAlt[];
extern s32 gShadeMode;
extern f64 gObjDrawRange;
extern u8 stream_state[];

/* Draws a run of track objects. Objects with flags bit 0 set are drawn in
 * chains: the first in-range object sets up the display list (texture/palette
 * commands) and starts a run, following objects in the run are kept when they
 * lie within a small distance of the previous one, and each kept object emits
 * its textured quad. Walks `count + 1` objects from `obj` and returns nothing. */
void drawTrackObjectRuns(void *ctx, Obj *obj, s32 count, Size *size, void *gfxCtx)
{
  u8 texLoaded;
  Xform xform;
  s16 delta[3];
  u8 dlStarted;
  s32 runStart;
  s32 visible;
  
  s32 mtxIdx;
  s32 camDx;
  s16 dx;
  s16 dy;
  s16 dz;
  u8 *camera;
  Gfx *dl;
  u16 quadId;
  f64 drawRange;
  texLoaded = 0;
  visible = 0;
  *((u16 *) (((u8 *) gfxCtx) + 0x78)) = 0;
  guMtxIdentF(xform.mat);
  runStart = 1;
  dlStarted = 0;
  if (count--)
  {
    drawRange = gObjDrawRange;
    do
    {
      if (obj->flags & 1)
      {
        if (!texLoaded)
        {
          texture_build_dl(gfxCtx, size, 0);
          texLoaded = 1;
        }
        if (runStart)
        {
          runStart = 0;
          if (!dlStarted)
          {
            dlStarted = runStart + 1;
            dl = gfx_get_dl(gfxCtx);
            
            if (gShadeMode == 5)
            {
              Gfx *_g = dl++;
              _g->w0 = 0xDE000000;
              #ifdef PORT
              _g->w1 = (uintptr_t) gTrackDlAlt;
#else
              _g->w1 = (u32) gTrackDlAlt;
#endif
            }
            else
            {
              Gfx *_g = dl++;
              _g->w0 = 0xDE000000;
              #ifdef PORT
              _g->w1 = (uintptr_t) gTrackDlNormal;
#else
              _g->w1 = (u32) gTrackDlNormal;
#endif
            }
            {
              Gfx *_g = dl++;
              _g->w0 = 0xDE000000;
#ifdef PORT
              _g->w1 = (uintptr_t) gTrackDlNormal;
#else
              _g->w1 = (u32) gTrackDlNormal;
#endif
            }
            {
              Gfx *_g = dl++;
              _g->w0 = 0xFA000000;
              _g->w1 = ((stream_state[0x6C27] << 24) | (stream_state[0x6C27] << 16)) | (stream_state[0x6C27] << 8);
            }
            {
              Gfx *_g = dl++;
              _g->w0 = 0xFB000000;
              _g->w1 = (((stream_state[0x6C26] << 24) | (stream_state[0x6C26] << 16)) | (stream_state[0x6C26] << 8)) | stream_state[0x6C28];
            }
            gfx_set_dl(gfxCtx, dl);
          }
          mtxIdx = mtx_pool_alloc();
          xform.mat[3][0] = obj->x;
          xform.mat[3][1] = obj->y;
          xform.mat[3][2] = obj->z;
          xform.origin[0] = obj->x;
          xform.origin[1] = obj->y;
          xform.origin[2] = obj->z;
          xform.offset[0] = 0;
          xform.offset[1] = 0;
          xform.offset[2] = 0;
          camera = *((u8 **) (stream_state + 0x7CD6));
          camDx = (*((f32 *) (camera + 0x118))) - ((f32) obj->x);
          if (__builtin_abs(camDx) <= 6000)
          {
            s32 camDz = (*((f32 *) (camera + 0x120))) - ((f32) obj->z);
            if (__builtin_abs(camDz) < 6001)
            {
              visible = objBuildWorldMatrix(mtxIdx, camera + 0x38, &xform);
              if (visible == 1)
              {
                gfx_push_mtx(gfxCtx, mtxIdx);
              }
            }
            else
            {
              visible = 0;
            }
          }
          else
          {
            visible = 0;
          }
        }
        else
        {
          dx = obj->x - xform.origin[0];
          delta[0] = dx;
          dy = obj->y - xform.origin[1];
          delta[1] = dy;
          dz = obj->z - xform.origin[2];
          delta[2] = dz;
          if (((((f64) abs(dx)) < drawRange) && (((f64) abs(dy)) < drawRange)) && (((f64) abs(dz)) < drawRange))
          {
            s32 heightDiff = obj->y;
            heightDiff = heightDiff - (*((s32 *) ((*((u8 **) (((u8 *) ctx) + 0x5C))) + 0x58)));
            heightDiff = __builtin_abs(heightDiff);
            if (heightDiff < 160)
            {
              xform.offset[0] = dx;
              xform.offset[1] = dy;
              xform.offset[2] = dz;
              goto draw;
            }
          }
          obj--;
          count++;
          runStart = 1;
          visible = 0;
        }
        draw:
        if (visible == 1)
        {
          quadId = dlAddColourQuad(gfxCtx, 0);
          gfx_set_quad_pos(gfxCtx, quadId, (s16) xform.offset[0], (s16) xform.offset[1], (s16) xform.offset[2], (s16) (obj->v0[0] + xform.offset[0]), (s16) (obj->v0[1] + xform.offset[1]), (s16) (obj->v0[2] + xform.offset[2]), (s16) (obj->v1[0] + xform.offset[0]), (s16) (obj->v1[1] + xform.offset[1]), (s16) (obj->v1[2] + xform.offset[2]), (s16) (obj->v2[0] + xform.offset[0]), (s16) (obj->v2[1] + xform.offset[1]), (s16) (obj->v2[2] + xform.offset[2]));
          gfx_set_quad_color(gfxCtx, quadId, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
          gfx_set_quad_uv(gfxCtx, quadId, 0, 0, size->w, 0, size->w, size->h, 0, size->h);
        }
        else
        {
          runStart = 1;
        }

      }
      obj++;
    }
    while (count--);
  }
}
