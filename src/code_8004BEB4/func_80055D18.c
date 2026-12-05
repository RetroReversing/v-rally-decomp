#include "common.h"

extern s32 gShadeMode;
extern u8 gDarkMode;
typedef struct { s8 a, b; } Pair;

typedef struct
{
  u16 x;
  u16 y;
  u16 z;
  Pair n[3];
  u16 flag;
} Rec;
typedef struct
{
  Rec *recs;
  u16 count;
} RecList;
typedef struct
{
  u8 col[16];
  u16 v[4];
  Pair n[3];
  u8 pad[2];
  u16 flag;
} Out;

/* Writes one render vertex per record in recList: the offset position, a shade
 * colour per corner taken from shade[] (or a fallback when gShadeMode == 2),
 * the normals and the flag. Advances *outPtr past the written vertices. */
void writeRenderVertices(Out **outPtr, RecList *recList, s32 offset, u8 *shade)
{
  Rec *rec;
  s32 count;
  s32 i;
  u8 fallback;
  u8 c;
  rec = recList->recs;
  count = recList->count;
  fallback = 0x8C;
  if (gDarkMode == 0)
  {
    fallback = 0x32;
  }
  for (i = 0; i < count; i++)
  {
    (*outPtr)->v[0] = rec->x + offset;
    (*outPtr)->v[1] = rec->y + offset;
    (*outPtr)->v[2] = rec->z + offset;
    (*outPtr)->v[3] = 0;
    if (gShadeMode != 2)
    {
      c = shade[rec->x];
    }
    else
    {
      c = fallback;
    }
    (*outPtr)->col[0] = c;
    (*outPtr)->col[1] = c;
    (*outPtr)->col[2] = c;
    (*outPtr)->col[3] = 6;
    c = fallback;
    if (gShadeMode != 2)
    {
      c = shade[rec->y];
    }
    (*outPtr)->col[4] = c;
    (*outPtr)->col[5] = c;
    (*outPtr)->col[6] = c;
    (*outPtr)->col[7] = 0;
    c = fallback;
    if (gShadeMode != 2)
    {
      c = shade[rec->z];
    }
    (*outPtr)->col[8] = c;
    (*outPtr)->col[9] = c;
    (*outPtr)->col[10] = c;
    (*outPtr)->col[11] = 0;
    (*outPtr)->col[12] = 0;
    (*outPtr)->col[13] = 0;
    (*outPtr)->col[14] = 0;
    (*outPtr)->col[15] = 0;
    (*outPtr)->n[0] = rec->n[0];
    (*outPtr)->n[1] = rec->n[1];
    (*outPtr)->n[2] = rec->n[2];
    (*outPtr)->pad[0] = 0;
    (*outPtr)->pad[1] = 0;
    (*outPtr)->flag = rec->flag;
    rec++;
    (*outPtr)++;
  }
}
