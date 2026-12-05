#include "common.h"

typedef struct Node
{
  u8 pad00[8];
  s16 level;
  u16 flags;
  u8 pad0C[0x40];
  s32 dataOffset;
  u8 pad50[8];
  struct Node *nextA;
  struct Node *nextB;
  u8 pad60[0x28];
  u16 count;
  u16 stride;
  u16 pieceType;
} Node;
s32 pathNodeState(Node *, u16 *);
s32 pathCountdownTick(u16 *, u16 *);
void pathRecorderStep(Node *, s32, u16, u16, s32, s32, s32);
extern u8 D_800ADFE1;

/* Walks the ring of track segments from car, deciding for each whether to emit
 * a path point (pathRecorderStep) and advancing to the next segment. */
/* Walks the ring of track segments from startNode, deciding for each whether to emit a path point via pathRecorderStep and advancing to the next segment. */ /* Walks the ring of track segments from startNode, deciding for each whether to emit a path point via pathRecorderStep and advancing to the next segment. */ void trackEmitPathPoints(Node *startNode)
{
  u16 curState[4];
  u16 nextState[4];
  s32 stateOne;
  s32 stateSix;
  u16 *nextStatePtr;
  s32 specialFlag;
  s32 doEmit;
  s32 emitMode;
  s32 skippedCount;
  s32 segDist;
  Node *segNode;
  Node *originNode;
  Node *curNode;
  Node *peekNode;
  Node *followNode;
  Node *linkNode;
  Node *advanceNode;
  u16 segType;
  u16 originType;
  u16 originFlags;
  u16 savedState0;
  s32 savedState1;
  skippedCount = 0;

  if (startNode->nextA != 0)
  {
    curNode = startNode;
  }
  else
  {
    curNode = startNode->nextB;
  }
  nextStatePtr = nextState;
  stateOne = 1;
  stateSix = 6;
  do {
  segNode = curNode->nextA;

  specialFlag = pathNodeState(curNode, &curState[0]);
  emitMode = 0;
  originNode = curNode;
  if (curState[1] != 0)
  {
    if (!(specialFlag & 0xFF))
    {
      peekNode = curNode->nextB;
      if (peekNode != NULL)
      {
        pathNodeState(peekNode, nextStatePtr);
        if (pathCountdownTick(&curState[0], nextStatePtr) != 0)
        {
          segType = curNode->pieceType;
          emitMode = 1;
          if ((segType != 0x1C) & (segType != 0x14))
          {
            goto block_21;
          }
          {
            if (segType == 0x1C)
            {
              curState[0] = stateOne;
              nextState[0] = stateOne;
              curState[1] = 2;
              nextState[1] = stateOne;
            }
            else
            {
              curState[0] = 0;
              nextState[0] = 0;
              emitMode = 5;
              if (curNode->flags & 0x100)
              {
                curState[1] = stateOne;
                nextState[1] = 2;
              }
              else
              {
                curState[1] = 2;
                nextState[1] = stateOne;
              }
            }
          }
        }
        else
          if (((curState[3] == 0) && (nextState[3] != 0)) && (curState[1] == nextState[1]))
        {
          if (curState[0] != 2)
          {
            curState[0] = curState[0] + 1;
          }
          block_21:
          linkNode = curNode->nextB;

          if (linkNode != NULL)
          {
            curNode = linkNode;
          }
        }
      }
    }
    if (skippedCount != 0)
    {
      if ((D_800ADFE1 != 0) || (segNode->level >= 2))
      {
        segNode = segNode->nextA;
      }
      segDist = ((u32)(segNode->count - 4) * segNode->stride) + segNode->dataOffset;
    }
    else if (curState[3] == 0)
    {
      segDist = segNode->dataOffset + (((segNode->count / 3) & 0xFFFF) * segNode->stride);
    }
    else
    {
      segDist = ((u32)(segNode->count >> 2) * segNode->stride) + segNode->dataOffset;
    }
    followNode = originNode->nextB;
    if (followNode != NULL)
    {
      doEmit = 1;
      if (curState[0] == 0)
      {
        originType = originNode->pieceType;
        if (((originType == followNode->pieceType) & (emitMode != 0)) && ((((u32) (originType - 0x1D)) < 2U) || (((u32) (originType - 0x12)) < 2U)))
        {
          doEmit = 0;
        }
      }
      if (doEmit != 0)
      {
        if (originNode->flags & 0x20)
        {
          emitMode = 2;
          nextState[1] = stateSix;
          nextState[0] = stateSix;
        }
        originFlags = originNode->flags;
        if (!(originFlags & 0x10))
        {
          if (originFlags & 0x80)
          {
            savedState1 = curState[1];
            savedState0 = curState[0];
            emitMode = 2;
            curState[1] = 9;
            curState[0] = stateSix;
            nextState[1] = savedState1;
            nextState[0] = savedState0;
          }
        }
        pathRecorderStep(segNode, emitMode, curState[1], curState[0], (s32) nextState[1], (s32) nextState[0], segDist);
        skippedCount = 0;
      }
    }
  }
  else
  {
    skippedCount += 1;
  }
  advanceNode = curNode->nextB;
  if (advanceNode != NULL)
  {
    curNode = advanceNode;
  }
  } while ((curNode != startNode) && (curNode->nextB != 0));
}
