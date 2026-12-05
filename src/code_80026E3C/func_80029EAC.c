#include "common.h"

#define W(p,o) (*(s32*)((char*)(p)+(o)))
#define U(p,o) (*(u16*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
typedef struct 
{
  s16 x;
  s16 y;
  s16 z;
} Vertex;
typedef struct 
{
  s16 h[9];
  unsigned int :16;
  unsigned int :32;
  unsigned int :32;
  unsigned int :32;
} Matrix;
typedef char MatrixSizeCheck[sizeof(Matrix)==32?1:-1];
typedef struct { char c; Matrix m; } MatrixAlignmentCheck;
#ifndef PORT
typedef char MatrixAlignCheck[sizeof(MatrixAlignmentCheck)==36?1:-1];
#endif
typedef union 
{
  struct 
  {
    s16 x;
    s16 z;
    u32 pad;
  } p;
  int word;
} Pair;
void cross_product(int *, int *, int *);
void vec3Cross(int *, int *, int *);
void crossSumPacked(int, int, int, int *);
void countLeadingBitRun(int, int *);
void *mat3_copy_transposed(void *, void *);
int *transformVecByMat3(s16 *, s16 *, int *);
int vec3_normalize_fixed(int *, int *);

/* Looks up the cell of a track sector's height grid under `pos`, builds the\n * local plane from the cell's two triangle edges, and (for special sector\n * indices) snaps the plane's height. Appends a plane record to the sector's\n * list and returns the depth (0 when the record was written). */
int addTrackPlaneRecord(void *sector, void *pos, int sectorIdx)
{
  Pair vA;
  Pair vB;
  Pair vP;
  int localPos[4];
  int edgeDown[4];
  int edgeSide[4];
  int edgeRight[4];
  int normal[4];
  Matrix planeMat;
  Matrix planeInv;
  s16 pointDelta[3];
  int sign;
  int row;
  int col;
  int cornerIdx;
  int rightIdx;
  int downIdx;
  int scratch;
  int planeType;
  int planeD;
  int cellIdx;
  u16 gridW;
  char *heightGrid;
  char *cellIds;
  char *record;
  Vertex *verts;
  heightGrid = P(P(sector, 140), sectorIdx * 4);
  row = W(P(sector, 96) + (sectorIdx * 4), 0);
  col = W(P(sector, 96) + (sectorIdx * 4), 48);
  gridW = U(heightGrid, 138);
  cellIds = P(heightGrid, 112);
  cornerIdx = (gridW * row) + col;
  vP.p.x = (*(s16 *)((unsigned char *)pos + 0));
  vP.p.z = (*(s16 *)((unsigned char *)pos + 4));
  rightIdx = cornerIdx + 1;
  vA.p.x = ((Vertex *) P(heightGrid, 84))[rightIdx].x;
  vA.p.z = ((Vertex *) P(heightGrid, 84))[rightIdx].z;
  downIdx = cornerIdx + gridW;
  vB.p.x = ((Vertex *) P(heightGrid, 84))[downIdx].x;
  vB.p.z = ((Vertex *) P(heightGrid, 84))[downIdx].z;
  cellIdx = (row * (gridW - 1)) + col;
  crossSumPacked(vA.word, vB.word, vP.word, &sign);
  planeType = downIdx;
  planeType++;
  scratch = rightIdx;
  if (sign < 0)
  {
    cornerIdx = planeType;
    rightIdx = downIdx;
    downIdx = scratch;
  }
  edgeRight[0] = ((Vertex *) P(heightGrid, 84))[rightIdx].x - ((Vertex *) P(heightGrid, 84))[cornerIdx].x;
  edgeRight[1] = ((Vertex *) P(heightGrid, 84))[rightIdx].y - ((Vertex *) P(heightGrid, 84))[cornerIdx].y;
  edgeRight[2] = ((Vertex *) P(heightGrid, 84))[rightIdx].z - ((Vertex *) P(heightGrid, 84))[cornerIdx].z;
  edgeDown[0] = ((Vertex *) P(heightGrid, 84))[downIdx].x - ((Vertex *) P(heightGrid, 84))[cornerIdx].x;
  edgeDown[1] = ((Vertex *) P(heightGrid, 84))[downIdx].y - ((Vertex *) P(heightGrid, 84))[cornerIdx].y;
  edgeDown[2] = ((Vertex *) P(heightGrid, 84))[downIdx].z - ((Vertex *) P(heightGrid, 84))[cornerIdx].z;
  if (((((unsigned) sectorIdx - 4U) < 2) | (sectorIdx == 10)) || (sectorIdx == 11))
  {
    int sx;
    int sy;
    int sz;
    scratch = 0;
    cross_product(edgeRight, edgeDown, normal);
    planeType = (sectorIdx == 4) * 2;
    if (sectorIdx == 5)
    {
      planeType = 3;
    }
    planeType &= -(sectorIdx != 10);
    if (sectorIdx == 11)
    {
      planeType = 1;
    }
    countLeadingBitRun(normal[0], &sx);
    countLeadingBitRun(normal[1], &sy);
    countLeadingBitRun(normal[2], &sz);
    if (((sx < 16) || (sy < 16)) || (sz < 16))
    {
      if (sx > sy)
      {
        sx = sy;
      }
      if (sx > sz)
      {
        sx = sz;
      }
      sx = 17 - sx;
      normal[0] >>= sx;
      normal[1] >>= sx;
      normal[2] >>= sx;
    }
    verts = (Vertex *) P(heightGrid, 84);
    planeD = ((unsigned)verts[cornerIdx].x * normal[0] + (unsigned)verts[cornerIdx].y * normal[1]) + (unsigned)verts[cornerIdx].z * normal[2];
    do
    {
      if (normal[1])
      {
        scratch = normal[2];
        do {
        scratch = (int)(((0U - normal[0]) * vP.p.x - (unsigned)scratch * vP.p.z) + (unsigned)planeD) / normal[1];
        } while (0);
      }
    }
    while (0);
    W(P(sector, 140), (planeType * 20) + 176) = (*(s16 *)((unsigned char *)pos + 0));
    W(P(sector, 140), (planeType * 20) + 180) = scratch;
    W(P(sector, 140), (planeType * 20) + 184) = (*(s16 *)((unsigned char *)pos + 4));
  }
  vec3_normalize_fixed(edgeRight, edgeRight);
  vec3_normalize_fixed(edgeDown, edgeDown);
  vec3Cross(edgeRight, edgeDown, edgeSide);
  vec3Cross(edgeDown, edgeSide, edgeRight);
  planeMat.h[0] = edgeDown[0];
  planeMat.h[1] = edgeDown[1];
  planeMat.h[2] = edgeDown[2];
  planeMat.h[3] = edgeSide[0];
  planeMat.h[4] = edgeSide[1];
  planeMat.h[5] = edgeSide[2];
  planeMat.h[6] = edgeRight[0];
  planeMat.h[7] = edgeRight[1];
  planeMat.h[8] = edgeRight[2];
  pointDelta[0] = (*(s16 *)((unsigned char *)pos + 0)) - ((Vertex *) P(heightGrid, 84))[cornerIdx].x;
  pointDelta[1] = (*(s16 *)((unsigned char *)pos + 2)) - ((Vertex *) P(heightGrid, 84))[cornerIdx].y;
  pointDelta[2] = (*(s16 *)((unsigned char *)pos + 4)) - ((Vertex *) P(heightGrid, 84))[cornerIdx].z;
  transformVecByMat3(planeMat.h, pointDelta, localPos);
  mat3_copy_transposed(&planeMat, &planeInv);
  planeMat = planeInv;
  { int depth;
  depth = (unsigned)localPos[1] * 16U;
  if (depth > 0) return depth;
  {
    planeType = depth;
    #ifdef PORT
    record = (char *)P(sector, 140) + 824;
    record += W(P(sector, 140), 820) * 48;
#else
    record = (char *)(824 + W(P(sector, 140), 820) * 48 + (u32)P(sector, 140));
#endif
    W(record, 40) = planeType;
    W(record, 36) = sectorIdx;
    W(record, 32) = 0;
    *((Matrix *) record) = planeMat;
    W(record, 44) = U(cellIds, cellIdx * 2);
    W(P(sector, 140), 820)++;
  }
  }
}
