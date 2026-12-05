#include "common.h"

typedef struct
{
  s16 x;
  s16 y;
  s16 z;
} Vertex;
typedef struct Grid
{
  char p[0xA];
  u16 flags;
  char pC[4];
  s16 matrix[10];
  s32 x;
  s32 y;
  s32 z;
  char p30[4];
  s32 minX;
  char p38[4];
  s32 maxX;
  char p40[4];
  s32 minZ;
  s32 maxZ;
  s32 index;
  char p50[4];
  Vertex *vertices;
  struct Grid *prev;
  struct Grid *next;
  char p60[12];
  u8 *tags;
  u16 *cells;
  char p74[20];
  u16 rows;
  u16 cols;
  char p8C[2];
  u8 flip;
  s8 pending;
} Grid;
void *mtx3_transform_vec3(void *, void *, void *);
void cullTrackCells(Grid *);
extern int gTrackFillParams[3];
extern u16 gTrackFlags;

/* Walks the ring of track grids starting at `ringStart`. Each grid's vertices are
 * transformed by its matrix (and flipped when the neighbour asked for it), the
 * cell/tag arrays are reversed to match, optional cell fill runs when gTrackFlags
 * has bit 0x400 set, and then each grid is stitched to its predecessor and its
 * world-space bounding box is recomputed. */
void setupTrackGridRing(Grid *ringStart)
{
  Vertex vtx;
  int worldPos[3];
  Grid *grid;
  Grid *prevGrid;
  int reverse;
  int cellCols;
  int cellRows;
  int count;
  int i;
  int hi;
  int lo;
  int off;
  int wx;
  int wz;
  int minX;
  int maxX;
  int minZ;
  int maxZ;
  int prevBase;
  int curBase;

  grid = ringStart;
  grid->flip = 1;
  reverse = 0;
  do
  {
    cellCols = grid->cols - 1;
    cellRows = grid->rows - 1;
    count = cellCols * cellRows;
    {
      int cellIdx;
      for (cellIdx = 0; cellIdx < count; cellIdx++)
      {
        if (grid->cells[cellIdx])
          break;
      }
    }
    count = grid->cols * grid->rows;
    for (i = 0; i < count; i++)
    {
      vtx = grid->vertices[i];
      mtx3_transform_vec3(grid->matrix, &vtx, &vtx);
      grid->vertices[i].x = vtx.x;
      grid->vertices[i].y = vtx.y - 15;
      grid->vertices[i].z = vtx.z;
    }
    if (reverse)
    {
      u8 flipState = grid->flip;
      grid->pending = flipState;
      if (!flipState && grid->next)
        grid->next->flip = 1;
      grid->flip = 1;
      for (lo = 0, hi = count - 1; lo < hi; lo++, hi--)
      {
        vtx = grid->vertices[hi];
        grid->vertices[hi] = grid->vertices[lo];
        grid->vertices[lo].x = vtx.x;
        grid->vertices[lo].y = vtx.y;
        grid->vertices[lo].z = vtx.z;
      }
      count = (grid->cols - 1) * (grid->rows - 1);
      for (lo = 0, hi = count - 1; lo < hi; lo++, hi--)
      {
        u16 swap;
        u8 tag;
        swap = grid->cells[hi];
        grid->cells[hi] = grid->cells[lo];
        grid->cells[lo] = swap;
        swap = grid->tags[hi];
        grid->tags[hi] = grid->tags[lo];
        grid->tags[lo] = swap;
      }
      reverse = 0;
      grid->index = grid->cols - grid->index - 1;
      grid->flags |= 0x100;
    }
    if ((gTrackFlags & 0x400) && gTrackFillParams[2])
    {
      int row;
      for (row = 0; row < cellRows; row++)
      {
        for (i = 0; i < cellCols; i++)
        {
          if ((unsigned) (grid->index + 1) < (unsigned) i || (unsigned) i < (unsigned) (grid->index - 2))
            grid->cells[row * cellCols + i] = 0;
          if ((unsigned) (grid->index + 1) < (unsigned) i)
          {
            int reach = gTrackFillParams[1] + 2;
            if ((unsigned) i < (unsigned) (grid->index + reach))
              grid->cells[row * cellCols + i] = gTrackFillParams[2];
          }
          else if ((unsigned) i < (unsigned) (grid->index - 2))
          {
            int reach = gTrackFillParams[0] + 3;
            if (grid->index - reach < i)
              grid->cells[row * cellCols + i] = gTrackFillParams[2];
          }
        }
      }
    }
    if (grid->pending)
    {
      grid->pending = 0;
      reverse = 1;
    }
    grid = grid->next;
  }
  while ((grid != ringStart) & (grid != 0));

  cullTrackCells(ringStart);
  grid = ringStart;
  do
  {
    if (grid->prev)
    {
      prevGrid = grid->prev;
      {
        int prevLastRow = (prevGrid->rows - 1) * prevGrid->cols;
        prevBase = prevLastRow + prevGrid->index;
      }
      curBase = grid->index;
      for (off = -5; off < 6; off++)
      {
        if ((unsigned) (grid->index + off) < grid->cols && (unsigned) (prevGrid->index + off) < prevGrid->cols)
        {
          int dX = prevGrid->x - grid->x;
          int dZ = prevGrid->z - grid->z;
          int srcIdx = prevBase + off;
          int dstIdx = curBase + off;
          grid->vertices[dstIdx].x = prevGrid->vertices[srcIdx].x + dX;
          grid->vertices[dstIdx].z = prevGrid->vertices[srcIdx].z + dZ;
          grid->vertices[dstIdx].y = prevGrid->vertices[srcIdx].y;
        }
      }
    }
    count = grid->cols * grid->rows;
    minZ = 10000000;
    minX = 10000000;
    maxZ = -10000000;
    maxX = -10000000;
    for (i = 0; i < count; i++)
    {
      wx = grid->x + grid->vertices[i].x;
      worldPos[0] = wx;
      wz = grid->z + grid->vertices[i].z;
      worldPos[2] = wz;
      if (wx < minX)
        minX = wx;
      if (maxX < wx)
        maxX = wx;
      if (wz < minZ)
        minZ = wz;
      if (maxZ < wz)
        maxZ = wz;
    }
    grid->minX = minX - 10;
    grid->maxX = maxX + 10;
    grid->minZ = minZ - 10;
    grid->maxZ = maxZ + 10;
    grid = grid->next;
  }
  while ((grid != ringStart) & (grid != 0));
}
