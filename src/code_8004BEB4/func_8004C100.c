#include "common.h"

void drawEdgeSegment(s32, s32, s32, s32, s32, s32);

/* Draws three edge segments of a menu box at layer `layer`: `x` is the left edge of the first
 * segment, `left` and `right` are the box sides, `bottom` is the lowest edge, and `midY` is
 * bottom - 16. Every segment uses colour 0xCC. */
void drawMenuBoxEdges(s32 layer, s32 x, s32 left, s32 bottom, u16 right)
{
  s32 curLayer = layer;
  s32 bottomY = bottom;
  u16 midY = bottomY - 0x10;
  s32 leftX = left & 0xFFFF;
  u16 rightX = right;
  u16 rightSaved;
  s32 color = 0xCC;
  midY &= 0xFFFF;
  drawEdgeSegment(curLayer, x & 0xFFFF, leftX, midY, leftX, color);
  rightX &= 0xFFFF;
  drawEdgeSegment(curLayer, midY, leftX, midY, rightX, color);
  rightSaved = rightX;
  rightX = bottomY;
  drawEdgeSegment(curLayer, midY, rightSaved, rightX & 0xFFFF, rightSaved, color);
}
