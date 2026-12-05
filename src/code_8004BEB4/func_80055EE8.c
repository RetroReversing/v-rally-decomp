#include "common.h"

extern s32 gShadeMode;
extern u8 gDarkMode;

typedef struct
{
  s8 u;
  s8 v;
} VertUV;

typedef struct
{
  u16 idx[4];
  VertUV uv[4];
  u16 last;
} InVertRec;

typedef struct
{
  u8 color[16];
  u16 pos[4];
  VertUV uv[4];
  u16 last;
} OutVertRec;

typedef struct
{
  InVertRec *records;
  u16 count;
} InVertList;

/* Expands each input record (four vertex indices, UVs and a tail word) into an
 * output vertex record: positions are the indices offset by posOffset, and each
 * vertex colour comes from shadeTbl, or from a fixed fallback colour when gShadeMode
 * is 2. Advances the output pointer once per record. */
void expandVertexRecords(OutVertRec **dst, InVertList *in, s32 posOffset, u8 *shadeTbl)
{
  InVertRec *rec = in->records;
  s32 count = in->count;
  s32 i;
  u8 fallbackCol;
  u8 vcol;
  fallbackCol = 0x8C;
  if (gDarkMode == 0)
  {
    fallbackCol = 0x32;
  }
  for (i = 0; i < count; rec++, i++)
  {
    (*dst)->pos[0] = ((int) rec->idx[0]) + posOffset;
    (*dst)->pos[1] = rec->idx[1] + posOffset;
    (*dst)->pos[2] = rec->idx[2] + posOffset;
    (*dst)->pos[3] = rec->idx[3] + posOffset;
    if (gShadeMode != 2)
    {
      vcol = shadeTbl[rec->idx[0]];
    }
    else
    {
      vcol = fallbackCol;
    }
    (*dst)->color[0] = vcol;
    (*dst)->color[1] = vcol;
    (*dst)->color[2] = vcol;
    (*dst)->color[3] = 10;
    if (gShadeMode != 2)
    {
      vcol = shadeTbl[rec->idx[1]];
    }
    else
    {
      vcol = fallbackCol;
    }
    (*dst)->color[4] = vcol;
    (*dst)->color[5] = vcol;
    (*dst)->color[6] = vcol;
    (*dst)->color[7] = 0;
    if (gShadeMode != 2)
    {
      vcol = shadeTbl[rec->idx[2]];
    }
    else
    {
      vcol = fallbackCol;
    }
    (*dst)->color[8] = vcol;
    (*dst)->color[9] = vcol;
    (*dst)->color[10] = vcol;
    (*dst)->color[11] = 0;
    if (gShadeMode != 2)
    {
      vcol = shadeTbl[rec->idx[3]];
    }
    else
    {
      vcol = fallbackCol;
    }
    (*dst)->color[12] = vcol;
    (*dst)->color[13] = vcol;
    (*dst)->color[14] = vcol;
    (*dst)->color[15] = 0;
    (*dst)->uv[0] = rec->uv[0];
    (*dst)->uv[1] = rec->uv[1];
    (*dst)->uv[2] = rec->uv[2];
    (*dst)->uv[3] = rec->uv[3];
    (*dst)->last = rec->last;
    (*dst)++;
  }
}
