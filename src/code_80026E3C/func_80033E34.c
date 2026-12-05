#include "common.h"

s32 getObjectSpeed(); void route_interp_point(void *,s32,s16,s16*);

/* Works out the position of an object `progress` steps along its track path and writes
 * the x, y, z result to out_pos. The lookahead depends on the speed from getObjectSpeed. */
/* Finds the position of an object progress steps ahead along its route. The lookahead grows with object speed, and the result is the route node position plus the interpolated offset. */ void routeLookaheadPosition(void *obj, s32 progress, void *outPos)
{
  s16 interpPos[3];
  void *routeNode;
  void *lookNode;
  void *routePath;
  s32 baseIndex;
  s32 lookahead;
  s32 targetIndex;
  void *nextNode;
  s32 objSpeed;
  s32 nodeCount;

  routePath = *(void **)((u8 *)obj + 0x8c);
  routeNode = *(void **)((u8 *)routePath + 0x2c);
  baseIndex = *(s32 *)((u8 *)*(void **)((u8 *)obj + 0x60) + 0x2c);
  objSpeed = getObjectSpeed();
  lookahead = (-(objSpeed >= 5000) & 5) | 4;
  if (objSpeed < 3000) lookahead = 3;
  if (objSpeed < 1000) lookahead = 2;
  nodeCount = *(u16 *)((u8 *)routeNode + 0x88);
  targetIndex = baseIndex + lookahead;
  if (targetIndex < nodeCount)
  {
    lookNode = routeNode;
  }
  else
  {
    nextNode = *(void **)((u8 *)routeNode + 0x5c);
    if (nextNode) routeNode = nextNode;
    targetIndex = (targetIndex - lookahead) - nodeCount + lookahead + 1;
    lookNode = routeNode;
  }
  route_interp_point(lookNode, targetIndex, (s16)progress, interpPos);
  *(s32 *)outPos = interpPos[0] + *(s32 *)((u8 *)routeNode + 0x24);
  *(s32 *)((u8 *)outPos + 4) = interpPos[1] + *(s32 *)((u8 *)routeNode + 0x28);
  *(s32 *)((u8 *)outPos + 8) = interpPos[2] + *(s32 *)((u8 *)routeNode + 0x2c);
}
