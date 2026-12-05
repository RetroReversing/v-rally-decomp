#include "common.h"

#define W(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u16*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
typedef struct 
{
  s16 x;
  s16 y;
  s16 z;
} Vec;
typedef struct { s32 v[3]; s32 pad[2]; } E20;
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 pad[0x10]; E20 s[12]; E20 d[12]; E20 o[12]; } Blk20;
extern char *gCarList;
void mat3_mul_vec3_q12(void *, void *, void *);
int walkGridCellEdges(void *, void *, int);
char *find_zone_at_pos(void *, void *);
void solveGridCellPoint(void *, void *, void *, int);
void track_edge_add_point(void *, void *, int, int);
int addTrackPlaneRecord(void *, void *, int);
void countLeadingBitRun(int, int *);
void vec3Square(void *, void *);
void func_8002C6EC(void *, void *);
void updateCarTrackProgress(void *);
static __inline__ void vadd(E20 *d, E20 *s, int *t)
{
  d->v[0] = s->v[0] + t[0];
  d->v[1] = s->v[1] + t[1];
  d->v[2] = s->v[2] + t[2];
}
/* Re-evaluates the 12 track probe points of an object against their grid cells, updates the track plane and edge records, then checks the object against other cars and refreshes its track progress. */
void updateObjectTrackRecords(char *obj)
{
int __repair_literal;

  int worldPos[3];
  int gridPos[3];
  Vec localPos;
  Vec savedPos;
  int shiftAmt[3];
  unsigned idx;
  char *cell;
  char *prevCell;
  char *other;
  int edge;
  int cellRow;
  int cellCol;
  int prevRow;
  int prevCol;
  
  int rowStride;
  int cellIndex;
  for (idx = 0; idx < 12; idx++)
  {
    mat3_mul_vec3_q12(P(obj, 0x5c) + 64, &((Blk20 *) P(obj, 0x80))->s[idx], &((Blk20 *) P(obj, 0x80))->d[idx]);
    vadd(&((Blk20 *) P(obj, 0x80))->o[idx], &((Blk20 *) P(obj, 0x80))->d[idx], (int *) (P(obj, 0x58) + 12));
  }
  prevCell = 0;

  for (idx = 0; idx < 12; idx++)
  {
    *(V3 *) worldPos = *(V3 *) &((Blk20 *) P(obj, 0x80))->o[idx];
    cell = ((char **) P(obj, 0x8c))[idx];
    localPos.x = worldPos[0] - W(cell, 36);
    localPos.y = worldPos[1] - W(cell, 40);
    localPos.z = worldPos[2] - W(cell, 44);
    edge = walkGridCellEdges(obj, &localPos, idx);
    if (edge > 0)
    {
      int prevRow;
      int prevCol;
      int __repair_literal;
      cellCol = 0;
      cellRow = 0;
      prevCol = ((int *) P(obj, 0x60))[idx + 12];
      prevRow = ((int *) P(obj, 0x60))[idx];
      savedPos = localPos;
      __repair_literal = edge;
      cell = find_zone_at_pos(prevCell = cell, worldPos);
      if (cell != prevCell)
      {
        switch (edge)
        {
          case 3:
          case 4:
            cellRow = -1;
            cellCol = -1;
            break;
          case 2:
          case 5:
          case 6:
            cellRow = 0;
            cellCol = prevCol - (W(prevCell, 76) - W(cell, 76));
            break;
          case 1:
          case 7:
          case 8:
            cellRow = U(cell, 136) - 2;
            cellCol = prevCol - (W(prevCell, 76) - W(cell, 76));
            break;
        }

        rowStride = U(cell, 138) - 1; cellIndex = cellRow * rowStride;
        if (!((u16 *) P(cell, 112))[cellIndex + cellCol])
        {
          cellCol = -1;
        }
        if (cellRow >= 0 && cellCol >= 0 && cellRow < U(cell, 136) - 1 && cellCol < U(cell, 138) - 1)
        {
          W(P(obj, 96), (idx * 4) + 48) = cellCol;
          W(P(obj, 96), idx * 4) = cellRow;
          P(P(obj, 140), idx * 4) = cell;
          localPos.x = worldPos[0] - W(cell, 36);
          localPos.y = worldPos[1] - W(cell, 40);
          localPos.z = worldPos[2] - W(cell, 44);
          edge = walkGridCellEdges(obj, &localPos, idx);
          if (edge)
          {
            edge = -edge;
          }
        }
        else
        {
          W(P(obj, 96), (idx * 4) + 48) = prevCol + prevCol - prevCol;
          W(P(obj, 96), idx * 4) = prevRow;
          #ifdef PORT
          cell = prevCell;
#else
          cell = (char *)((int)prevCell + (int)prevCell - (int)prevCell);
#endif
          P(P(obj, 140), idx * 4) = cell;
          localPos = savedPos;
          edge = -__repair_literal;
        }
      }
      else
      {
        edge = -edge;
      }
    }
    if (idx < 4)
    {
      mat3_mul_vec3_q12(P(obj, 88) + 252, (P(obj, 128) + 16) + (idx * 20), worldPos);
      worldPos[0] <<= 2;
      worldPos[1] <<= 2;
      worldPos[2] <<= 2;
      worldPos[0] += W(P(obj, 88), 232);
      worldPos[1] += W(P(obj, 88), 236);
      worldPos[2] += W(P(obj, 88), 240);
      gridPos[0] = worldPos[0] - (W(cell, 36) << 4);
      gridPos[1] = worldPos[1] - (W(cell, 40) << 4);
      gridPos[2] = worldPos[2] - (W(cell, 44) << 4);
      if (edge < 0)
      {
        if (idx == 0)
        {
          shiftAmt[0] = 11;
        }
        if (idx == 1)
        {
          shiftAmt[0] = 10;
        }
        if (idx == 2)
        {
          shiftAmt[0] = 5;
        }
        if (idx == 3)
        {
          shiftAmt[0] = 4;
        }
        {
          int cellIndex = shiftAmt[0] * 4;
          W(P(obj, 96), (idx * 4) + 48) = W(P(obj, 96), cellIndex + 48);
          #ifdef PORT
          W(P(obj, 96), idx * 4) = *(int *)(P(obj, 96) + cellIndex);
#else
          W(P(obj, 96), idx * 4) = *(int *)(cellIndex + (int)P(obj, 96));
#endif
          #ifdef PORT
          P(P(obj, 140), idx * 4) = *(char **)(P(obj, 140) + cellIndex);
#else
          P(P(obj, 140), idx * 4) = *(char **)(cellIndex + (int)P(obj, 140));
#endif
        }
        solveGridCellPoint(obj, gridPos, &localPos, idx);
      }
      else
        solveGridCellPoint(obj, gridPos, &localPos, idx);
    }
    else if (edge < 0)
    {
      track_edge_add_point(obj, &localPos, idx, edge);
    }
    else
    {
      addTrackPlaneRecord(obj, &localPos, idx);
    }
  }

  for (other = P(gCarList, 0); other; other = P(other, 4))
  {
    if (((other == obj) || (W(other, 20) & 64)) || (W(obj, 20) & 64))
    {
      continue;
    }
    worldPos[0] = W(P(obj, 92), 84) - W(P(other, 92), 84);
    worldPos[1] = W(P(obj, 92), 88) - W(P(other, 92), 88);
    worldPos[2] = W(P(obj, 92), 92) - W(P(other, 92), 92);
    countLeadingBitRun(worldPos[0], shiftAmt);
    countLeadingBitRun(worldPos[1], shiftAmt + 1);
    countLeadingBitRun(worldPos[2], shiftAmt + 2);
    if (((shiftAmt[0] < 17) || (shiftAmt[1] < 17)) || (shiftAmt[2] < 17))
    {
      if (shiftAmt[0] > shiftAmt[1])
      {
        shiftAmt[0] = shiftAmt[1];
      }
      if (shiftAmt[0] > shiftAmt[2])
      {
        shiftAmt[0] = shiftAmt[2];
      }
      shiftAmt[0] = 17 - shiftAmt[0];
      worldPos[0] >>= shiftAmt[0];
      worldPos[1] >>= shiftAmt[0];
      worldPos[2] >>= shiftAmt[0];
    }
    vec3Square(worldPos, worldPos);
    worldPos[0] += worldPos[1] + worldPos[2];
    if (worldPos[0] <= 0x4e1ff)
    {
      func_8002C6EC(obj, other);
    }
  }

  updateCarTrackProgress(obj + idx - idx);
}
