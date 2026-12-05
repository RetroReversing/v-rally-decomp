#include "common.h"

s32 angle_atan2_thunk();
extern f64 D_800A48E0;
extern f64 D_800A48E8;
extern f64 D_800A48F0;
extern f64 D_800A48F8;

/* Returns a steering-style offset for obj: the two heading differences (each taken modulo
 * 4096 and wrapped to the short way round) blended by weights that depend on the distance
 * in obj->0x58, then subtracted from the value at obj->0x58+8. */
s32 cameraSteerOffset(void *obj)
{
  f64 new_var;
  s32 headingA;
  s32 headingB;
  s32 absDist;
  s32 tmp;
  s32 tmp2;
  f32 dist;
  f32 __repair_fv1_1;
  f32 wA;
  f32 wB;

  wA = 100.0f;
  wB = 0.0f;
  headingA = angle_atan2_thunk(*((s16 *) (((char *) (*((void **) (((char *) obj) + 0x5C)))) + 0x50)), *((s16 *) (((char *) (*((void **) (((char *) obj) + 0x5C)))) + 0x44)));
  headingB = angle_atan2_thunk(*((s32 *) (((char *) (*((void **) (((char *) obj) + 0x58)))) + 0x28)), *((s32 *) (((char *) (*((void **) (((char *) obj) + 0x58)))) + 0x20)));
  dist = (f32) (*((s32 *) (*((void **) (((char *) obj) + 0x58)))));
  if (dist < 2400.0f)
  {
    if (!(dist < 1200.0f))
    {
      absDist = (s32) dist;
      if (absDist < 0)
      {
        absDist = -absDist;
      }
      __repair_fv1_1 = (f32) (0x960 - absDist);
      wA = (f32) ((((f64) (__repair_fv1_1 * 0.00083333335f)) * D_800A48E0) + D_800A48E8);
      wB = (f32) (D_800A48F0 - ((f64) wA));
    }
  }
  else
  {
    wA = 25.0f;
    wB = 75.0f;
  }
  tmp = -0x400;
  tmp = headingA < tmp;
  if (tmp && (headingB >= 0x401))
  {
    headingA += 0x1000;
  }
  if ((headingB < (-0x400)) && (headingA >= 0x401))
  {
    headingB += 0x1000;
  }
  headingA = (s32) (((f64) ((wA * ((f32) headingA)) + (wB * ((f32) headingB)))) * D_800A48F8);
  tmp2 = *((s32 *) (((char *) (*((void **) (((char *) obj) + 0x58)))) + 8));
  return tmp2 - headingA;
}
