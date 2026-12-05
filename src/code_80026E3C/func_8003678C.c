#include "common.h"

void *gfx_get_dl(s32);
s32 gfx_set_dl(s32, void *);
s32 gfx_push_mtx(s32, s32);
s32 gfx_set_quad_pos(s32, s32, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 gfx_append_quad(s32, s32);
s32 gfx_set_quad_color(s32, s32, u8, u8, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 objBuildWorldMatrix(s32, void *, void *);
s32 mtx_pool_alloc();
f32 mat4TransformPoint(void *, f32, f32, f32, f32 *, f32 *, f32 *);
s32 smoke_update_particles(s16 *, s32);
s32 guMtxIdentF(void *);
extern s32 gSpriteDlSetup;
extern void *gCamera;
extern void *gEntList;

/* Projects each 0x14-byte entry of the sprite list in 'recs' into screen space
 * with the current camera matrix, and emits a display-list quad for every
 * entry that lands in front of the camera. Entries that fail the test get
 * their y set to the off-screen marker 1001. */
void emitSpriteQuads(s16 *recs, s32 dl, u8 mode)
{
  s32 offScreenY;
  f32 mtx[16];
  f32 screenPos[4];
  volatile f32 scale[4];
  f32 objX;
  f32 objY;
  f32 depth;
  s16 recY;
  s32 tex;
  s32 mtxSlot;
  s32 texRaw;
  char *unusedPtr;
  s32 count;
  s32 drewAny;
  void *dlCmd;

  guMtxIdentF(&mtx);
  drewAny = 0;
  mtxSlot = mtx_pool_alloc();
  mtx[12] = *((f32 *) (((char *) gCamera) + 0x118));
  mtx[13] = *((f32 *) (((char *) gCamera) + 0x11C));
  mtx[14] = *((f32 *) (((char *) gCamera) + 0x120));
  objBuildWorldMatrix(mtxSlot, gCamera + 0x38, &mtx);
  smoke_update_particles(recs, mode & 0xFF);
  dlCmd = gfx_get_dl(dl);
  *((s32 *) (((char *) dlCmd) + 0)) = 0xDE000000;
  *((s32 **) (((char *) dlCmd) + 4)) = &gSpriteDlSetup;
  gfx_set_dl(dl, dlCmd + 8);
  count = *((s32 *) (((char *) gEntList) + 8));
  unusedPtr = ((char *) recs) + 15;
  if ((count--) != 0)
  {
    offScreenY = 0x3E9;
    do
    {
      recY = *((s16 *) (((char *) recs) + 2));
      if ((((((((recY != 0) && ((depth = mat4TransformPoint(gCamera + 0xB8, (f32) (*recs), (f32) recY, (f32) (*((s16 *) (((char *) recs) + 4))), &screenPos[0], &screenPos[1], &screenPos[2]), screenPos[0] < 1.0f))) && (screenPos[0] > (-1.0f))) && (screenPos[1] < 1.0f)) && (screenPos[1] > (-1.0f))) && (screenPos[2] < 1.0f)) && (screenPos[2] > (-1.0f))) && (((f64) depth) >= 0.0))
      {
        if (!(drewAny & 0xFF))
        {
          drewAny = 1;
          gfx_push_mtx(dl, mtxSlot);
        }
        texRaw = gfx_append_quad(dl, 0);
        objX = *((f32 *) (((char *) gCamera) + 0x148));
        scale[0] = objX;
        objY = *((f32 *) (((char *) gCamera) + 0x150));
        scale[2] = objY;
        tex = texRaw & 0xFFFF;
        gfx_set_quad_pos(dl, tex, (s16) ((s32) (((f32) (*recs)) - objX)), *((s16 *) (((char *) recs) + 2)), (s32) ((s16) ((s32) (((f32) (*((s16 *) (((char *) recs) + 4)))) - objY))), (s32) ((s16) ((s32) ((((f32) (*recs)) - scale[0]) + 2.0f))), (s32) ((s16) (((u16) (*((s16 *) (((char *) recs) + 2)))) + 2)), (s32) ((s16) ((s32) ((((f32) (*((s16 *) (((char *) recs) + 4)))) - scale[2]) + 2.0f))), (s32) ((s16) ((s32) ((((f32) (*((s16 *) (((char *) recs) + 6)))) + scale[0]) + 1.0f))), (s32) ((s16) ((*((u16 *) (((char *) recs) + 8))) + 1)), (s32) ((s16) ((s32) ((((f32) (*((s16 *) (((char *) recs) + 10)))) + scale[2]) + 1.0f))), (s32) ((s16) ((s32) (((f32) (*((s16 *) (((char *) recs) + 6)))) + scale[0]))), (s32) ((s16) (*((u16 *) (((char *) recs) + 8)))), (s32) ((s16) ((s32) (((f32) (*((s16 *) (((char *) recs) + 10)))) + scale[2]))));
        gfx_set_quad_color(dl, tex, *((u8 *) (((char *) recs) + 13)), *((u8 *) (((char *) recs) + 14)), (s32) (*((u8 *) (((char *) recs) + 15))), (s32) (*((u8 *) (((char *) recs) + 13))), (s32) (*((u8 *) (((char *) recs) + 14))), (s32) (*((u8 *) (((char *) recs) + 15))), (s32) (*((u8 *) (((char *) recs) + 16))), (s32) (*((u8 *) (((char *) recs) + 17))), (s32) (*((u8 *) (((char *) recs) + 18))), (s32) (*((u8 *) (((char *) recs) + 13))), (s32) (*((u8 *) (((char *) recs) + 17))), (s32) (*((u8 *) (((char *) recs) + 18))));
      }
      else
      {
        *((s16 *) (((char *) recs) + 2)) = (s16) offScreenY;
      }
      recs += 0xA;
    }
    while ((count--) != 0);
  }
}
