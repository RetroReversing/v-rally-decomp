#include "common.h"

extern s32 D_800A1860;
extern s32 D_800A1864;
extern s32 D_800A1868;
extern s32 D_800A186C;
extern s32 D_800A1870;
extern s32 D_800A1874;
extern f32 sSavedCosX;
extern f32 sSavedCosY;
extern u8 gGameState[];
extern u8 gOrderState[];
extern u8 stream_state[];
s32 mat3_copy_transposed(u8 *arg0, s32 *arg1);
void *mtx3_transform_vec3(void *, void *, void *);
f32 sqrtf(f32);
#define ORG(i) (((s32 *)(gOrderState + 0x6E8C))[i])
#define G(i) (((s32 *)(stream_state + 0x5D32))[i])
#define GF(i) (((f32 *)(stream_state + 0x5D32))[i])

/* Checks whether the object at obj sits inside the cone of the two stored
 * track lines. Both line ends are rotated into the camera frame, the line
 * direction is normalised, and the object's direction is compared with the
 * two cone limits. Returns the table value for the cone, or 0xFF outside it. */
u8 objInsideSightCone(u8 *obj)
{
  s16 objPos[3];
  s16 lineStart[3];
  s16 lineEnd[3];
  s32 rot[8];
  f32 dirX, dirY, dirZ, len, sumSq;
  f32 relX, relY, relZ, len2, dot;
  s32 cone;

  mat3_copy_transposed(gOrderState + 0x6E78, rot);
  lineStart[0] = D_800A1860 - ORG(0);
  lineStart[1] = D_800A1864 - ORG(1);
  lineStart[2] = D_800A1868 - ORG(2);
  mtx3_transform_vec3(rot, lineStart, lineStart);
  lineEnd[0] = D_800A186C - ORG(0);
  lineEnd[1] = D_800A1870 - ORG(1);
  lineEnd[2] = D_800A1874 - ORG(2);
  mtx3_transform_vec3(rot, lineEnd, lineEnd);
  dirX = lineStart[0] - lineEnd[0];
  dirY = lineStart[1] - lineEnd[1];
  dirZ = lineStart[2] - lineEnd[2];
  sumSq = dirX * dirX;
  sumSq += dirY * dirY;
  sumSq += dirZ * dirZ;
  len = sqrtf(sumSq);
  dirX /= len;
  dirY /= len;
  dirZ /= len;
  G(0) = lineStart[0];
  G(1) = lineStart[1];
  G(2) = lineStart[2];
  G(3) = lineEnd[0];
  G(4) = lineEnd[1];
  G(5) = lineEnd[2];
  GF(6) = sSavedCosX;
  GF(7) = sSavedCosY;
  objPos[0] = ((s32 *)(*(u8 **)(obj + 0x5C) + 0x54))[0] - ORG(0);
  objPos[1] = ((s32 *)(*(u8 **)(obj + 0x5C) + 0x54))[1] - ORG(1);
  objPos[2] = ((s32 *)(*(u8 **)(obj + 0x5C) + 0x54))[2] - ORG(2);
  mtx3_transform_vec3(rot, objPos, objPos);
  relX = G(0) - objPos[0];
  relY = G(1) - objPos[1];
  cone = G(2) - objPos[2];
  relZ = cone;
  sumSq = relX * relX;
  sumSq += relY * relY;
  sumSq += relZ * relZ;
  len2 = sqrtf(sumSq);
  relX /= len2;
  relY /= len2;
  relZ /= len2;
  dot = relX * dirX;
  dot += relY * dirY;
  dot += relZ * dirZ;
  cone = 0xFF;
  if (!(GF(6) < dot) && !(GF(7) < dot)) {
    cone = gGameState[0x6BE7];
  }
  return cone;
}
