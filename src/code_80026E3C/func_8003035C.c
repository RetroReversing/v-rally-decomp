#include "common.h"

typedef struct { u16 x; u16 y; u16 z; } V303;
typedef struct { s16 x; s16 y; s16 z; s16 pad; } SV303;
typedef struct
{
  u8 pad[0x4C];
  s32 base;
  u32 pad50;
  V303 *table;
  u8 pad58[0x32];
  u16 stride;
} O303;
s32 int_sqrt(s32);

/* Returns where pos lies along the track row rowIndex of track, as a value in
 * 0..1000 (500 is on the row's point). The neighbouring row on the side pos is
 * on is used for the segment; the distance ratio gives the position within it. */
s32 trackRowPosition(void *track, s32 rowIndex, void *pos)
{
  SV303 edge;
  SV303 toPos;
  SV303 prevEdge;
  s32 vertIdx;
  s32 ratio;
  s32 distToPos;
  vertIdx = rowIndex * (*(u16 *)((u8 *)track + 0x8A)) + (*(s32 *)((u8 *)track + 0x4C));
  prevEdge.x = (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx - 2) * 6 + 0)) - (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx) * 6 + 0));
  prevEdge.z = (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx - 2) * 6 + 4)) - (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx) * 6 + 4));
  edge.x = (*(u16 *)((u8 *)pos + 0)) - (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx) * 6 + 0));
  edge.z = (*(u16 *)((u8 *)pos + 4)) - (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx) * 6 + 4));
  if (prevEdge.x * edge.x + prevEdge.z * edge.z > 0)
  {
    edge.x = (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx - 2) * 6 + 0)) - (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx) * 6 + 0));
    edge.z = (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx - 2) * 6 + 4)) - (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx) * 6 + 4));
    toPos.x = (*(u16 *)((u8 *)pos + 0)) - (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx) * 6 + 0));
    toPos.z = (*(u16 *)((u8 *)pos + 4)) - (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx) * 6 + 4));
    ratio = int_sqrt(edge.x * edge.x + edge.z * edge.z);
    distToPos = int_sqrt(toPos.x * toPos.x + toPos.z * toPos.z);
    ratio = distToPos * 1000 / ratio;
    ratio = 500 - ratio / 2;
  }
  else
  {
    edge.x = (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx + 2) * 6 + 0)) - (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx) * 6 + 0));
    edge.z = (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx + 2) * 6 + 4)) - (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx) * 6 + 4));
    toPos.x = (*(u16 *)((u8 *)pos + 0)) - (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx) * 6 + 0));
    toPos.z = (*(u16 *)((u8 *)pos + 4)) - (*(u16 *)(*(u8 **)((u8 *)track + 0x54) + (vertIdx) * 6 + 4));
    ratio = int_sqrt(edge.x * edge.x + edge.z * edge.z);
    distToPos = int_sqrt(toPos.x * toPos.x + toPos.z * toPos.z);
    ratio = distToPos * 1000 / ratio;
    ratio = ratio / 2 + 500;
  }
  return ratio;
}
