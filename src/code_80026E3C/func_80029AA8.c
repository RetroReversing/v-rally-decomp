#include "common.h"

typedef struct Vertex3
{
  s16 x;
  s16 y;
  s16 z;
} Vertex3;
typedef struct PairHalves
{
  u16 x;
  u16 z;
} PairHalves;
typedef struct Inv4
{
  s32 a;
  s32 b;
  s32 c;
  s32 d;
} Inv4;
void crossSumPacked(s32, s32, s32, s32 *);
void vec3_normalize_fixed(s32 *, s32 *);
void vec3Cross(s32 *, s32 *, s32 *);
void mat3_mul_vec3_q12(void *, void *, void *);
void mat3_copy_transposed(void *, void *);
typedef struct Grid29
{
  u8 pad0[0x54];
  Vertex3 *verts;
  u8 pad58[0x18];
  u16 *attr;
  u8 pad74[0x16];
  u16 count;
} Grid29;
typedef struct Obj29
{
  u8 pad0[0x60];
  s32 *table;
  u8 pad64[0x1C];
  s32 *out;
  u8 pad84[8];
  s32 *grids;
} Obj29;
static inline int inline_fn(int arg0)
{
  return arg0 + 0x310;
}

/* Solves the sample point's position inside grid cell cellIdx (a 2x2 quad of verts).
   Builds the cell's basis from the right and down edges, inverts it, and stores the
   clamped in-cell coordinate in obj->out[cellIdx] and the cell attribute at +0x320.
   The inverse matrix is also written into the grid's block in obj->grids. */
void solveGridCellPoint(Obj29 *obj, s32 *samplePoint, Vertex3 *sampleVert, s32 cellIdx)
{
  PairHalves rightXZ;
  PairHalves downXZ;
  PairHalves sampleXZ;
  int unit;
  s32 solvedPos[4];
  s32 offset[4];
  s32 downEdge[4];
  s32 normal[4];
  int dstBase;
  s32 rightEdge[4];
  s16 mat[16];
  s32 invMat[8];
  volatile long sideSign;
  s32 cellAttrIdx;
  Grid29 *grid;
  u16 *cellAttr;
  s32 baseIdx;
  s32 downIdx;
  union { s32 index; s32 *ptr; } rightRef;
  Inv4 *matInvPtr;
  s32 diagIdx;
  s32 clampedRow;
  s32 *slotPtr;
  s32 cellRow;
  s32 cellCol;
  s32 origRightIdx;
  s32 gridWidth;
  Inv4 *dstInv;
  #ifdef PORT
  grid = ((Grid29 **) obj->grids)[cellIdx];
#else
  grid = *((Grid29 **) (((s32) obj->grids) + (cellIdx * 4)));
#endif
  #ifdef PORT
  slotPtr = (s32 *) ((char *) obj->table + cellIdx * 4);
#else
  slotPtr = (s32 *) ((cellIdx * 4) + ((s32) obj->table));
#endif
  cellRow = slotPtr[0];
  cellCol = slotPtr[12];
  gridWidth = grid->count;
  cellAttr = grid->attr;
  sampleXZ.x = sampleVert->x;
  sampleXZ.z = sampleVert->z;
  baseIdx = gridWidth * cellRow + cellCol;
  unit = 1;
  downIdx = baseIdx + gridWidth;
  rightRef.index = baseIdx + unit;
  cellAttrIdx = (cellRow * (gridWidth - unit)) + cellCol;
  rightXZ.x = grid->verts[rightRef.index].x;
  rightXZ.z = grid->verts[rightRef.index].z;
  downXZ.x = grid->verts[downIdx].x;
  diagIdx = downIdx + unit;
  origRightIdx = rightRef.index;
  downXZ.z = grid->verts[downIdx].z;
  crossSumPacked(*((s32 *) (&rightXZ)), *((s32 *) (&downXZ)), *((s32 *) (&sampleXZ)), &sideSign);
  if (sideSign < 0)
  {
    do
    {
      baseIdx = diagIdx;
      rightRef.index = downIdx;
    }
    while (0);
    downIdx = origRightIdx;
  }
  rightEdge[0] = grid->verts[rightRef.index].x - grid->verts[baseIdx].x;
  rightEdge[unit] = grid->verts[rightRef.index].y - grid->verts[baseIdx].y;
  rightEdge[2] = grid->verts[rightRef.index].z - grid->verts[baseIdx].z;
  downEdge[0] = grid->verts[downIdx].x - grid->verts[baseIdx].x;
  downEdge[unit] = grid->verts[downIdx].y - grid->verts[baseIdx].y;
  downEdge[2] = grid->verts[downIdx].z - grid->verts[baseIdx].z;
  rightRef.ptr = rightEdge;
  vec3_normalize_fixed(rightRef.ptr, rightRef.ptr);
  vec3_normalize_fixed(downEdge, downEdge);
  vec3Cross(rightRef.ptr, downEdge, normal);
  vec3Cross(downEdge, normal, rightRef.ptr);
  mat[0] = downEdge[0];
  mat[unit] = downEdge[unit];
  mat[2] = downEdge[2];
  mat[3] = normal[0];
  matInvPtr = (Inv4 *) mat;
  mat[4] = normal[unit];
  mat[5] = normal[2];
  mat[6] = rightEdge[0];
  mat[7] = rightEdge[unit];
  mat[8] = rightEdge[2];
  offset[0] = samplePoint[0] - (grid->verts[baseIdx].x * 16);
  offset[unit] = samplePoint[unit] - (grid->verts[baseIdx].y * 16);
  offset[2] = samplePoint[2] - (grid->verts[baseIdx].z * 16);
  mat3_mul_vec3_q12(mat, offset, solvedPos);
  mat3_copy_transposed(mat, invMat);
  *((Inv4 *) mat) = *((Inv4 *) invMat);
  *(matInvPtr + unit) = *(((Inv4 *) invMat) + unit);
  clampedRow = (solvedPos[unit] < unit) ? (solvedPos[unit]) : (0);
  #ifdef PORT
  *(s32 *) ((char *) obj->out + cellIdx * 4 + 0x310) = clampedRow;
#else
  *((s32 *) inline_fn(((s32) obj->out) + (cellIdx * 4))) = clampedRow;
#endif
  #ifdef PORT
  *(s32 *) ((char *) obj->out + cellIdx * 4 + 0x320) = cellAttr[cellAttrIdx];
#else
  *((s32 *) ((((s32) obj->out) + (cellIdx * 4)) + 0x320)) = cellAttr[cellAttrIdx];
#endif
  dstBase = 0x30;
  #ifdef PORT
  dstInv = (Inv4 *) ((char *) obj->grids + 0x30 + cellIdx * 32);
#else
  dstBase = ((s32) obj->grids) + dstBase;
#endif
  #ifndef PORT
  dstInv = (Inv4 *) ((cellIdx * 32) + dstBase);
#endif
  dstInv[0] = *((Inv4 *) mat);
  dstInv[unit] = *(((Inv4 *) mat) + unit);
}
