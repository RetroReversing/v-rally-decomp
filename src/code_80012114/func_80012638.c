#include "common.h"

extern int D_800AE004;
s32 getCounterValue(void *);
void *streamSetCurrent(void *);
u64 osGetTime(void);
s32 rand_next15(void);
s32 rand_seed();
extern u8 gEmptyNodeCount;
extern s32 gPadFlags;
extern char gGameState[];
extern char stream_state[];
typedef struct { s32 x, y, z; } Vec;
typedef struct Node {
  u8 p0[8];
  s16 type;
  u8 pA[2];
  Vec pos;
  u8 p18[0xC];
  struct Node *next;
  struct Node *sub;
  s32 f2C_pad[0xB];
  struct Node *f58;
  struct Node *f5C;
  struct Node *f60;
  u8 p64[0x18];
  struct Node *f7C;
  u8 p80[8];
  u16 f88;
} Node;
typedef struct {
  u8 p0[0x88];
  u32 timer;
  Node *target;
} Ctl;
typedef struct Obj {
  u8 p0[0x28];
  s32 f28;
  u8 p2c[0x2c];
  Node *f58;
  u8 p5c[4];
  struct Obj *f60;
  u8 p64[0x28];
  struct Obj *f8C;
} Obj;
typedef struct {
  u8 p0[0x20];
  u16 flags;
  u8 p22[2];
  Obj *node;
  u8 p28[0xe0];
  s32 f108;
  u8 p10c[8];
  f32 f114, f118, f11c, f120, f124, f128, f12c;
  s32 f130;
  f32 f134;
  s32 f138;
} Cam;

/* Chase-camera AI: picks the next track node for the target from the nodes in the
   groups ahead of the player (nearest first, with a random skip once a target is
   reached) and aims the camera at the target and the player. Does nothing while
   the race flags or the pause byte are set. */
void updateChaseCamera(Ctl *ctl)
{
  Cam *cam;
  Vec offset;
  Vec playerPos;
  Obj *followObj;
  Node *firstGroup;
  Node *group;
  Node *bestNode;
  Node *bestGroup;
  Node *candidate;
  Node *nextGroup;
  Node *aheadGroup;
  s32 targetSeen;
  s32 counter;
  s32 unused;
  s16 count;
  u32 minDistSq;
  u32 distSq;

  rand_seed((u32) osGetTime());
  cam = *(Cam **)(stream_state + 0x7cd6);
  bestGroup = NULL;
  cam->f130 = 0;
  cam->f134 = 100.0f;
  cam->f138 = 0;
  cam->f114 = 1.0f;
  if (!(gPadFlags & 2) && gEmptyNodeCount == 0 && D_800AE004 != 0) {
    followObj = cam->node;
    playerPos = followObj->f58->pos;
    counter = getCounterValue(followObj);
    firstGroup = *(Node **)&followObj->f8C->f28;
    bestNode = NULL;
    group = firstGroup;
    if (firstGroup->f58 != NULL) group = firstGroup->f58;
    minDistSq = 99999999;
    count = 0;
    do {
      targetSeen = 0;
      if (group->f7C != NULL) {
        candidate = group->f7C;
        do {
          if (candidate == ctl->target) targetSeen = 1;
          offset.x = playerPos.x - candidate->pos.x;
          offset.z = playerPos.z - candidate->pos.z;
          distSq = (offset.x >> 4) * (offset.x >> 4) + (offset.z >> 4) * (offset.z >> 4);
          if (minDistSq >= distSq) {
            minDistSq = distSq;
            bestNode = group->f7C;
            bestGroup = group;
          }
          if (group->f7C == group->f7C->next) break;
          candidate = candidate->next;
        } while (candidate != NULL);
        if (targetSeen) bestNode = ctl->target;
      }
      if (group->f5C != NULL) group = group->f5C;
      count++;
    } while (count < 3);
    if (bestNode != NULL) {
      if (ctl->target != bestNode && ctl->timer >= 0x33) {
        if (bestGroup == firstGroup)
        {
          distSq = followObj->f60->f28;
          if ((u32)(bestGroup->f88 - distSq) < 10U)
          {
            nextGroup = bestGroup->f5C;
            if (nextGroup != NULL)
            {
              if (nextGroup->f7C != NULL)
              {
                bestNode = nextGroup->f7C;
                bestGroup = nextGroup;
              }
            }
          }
        }
        if (((counter >= 0x83) & (bestGroup != NULL)) && ((aheadGroup = bestGroup->f5C, aheadGroup != NULL)))
        {
          targetSeen = bestGroup != NULL;
          if (bestGroup->type != 1)
          {
            if (aheadGroup->f7C != NULL)
            {
              bestNode = aheadGroup->f7C;
            }
            goto block_33;
          }
        }
        else
        {
          block_33:
          targetSeen = bestGroup != NULL;
        }
        if ((bestGroup != NULL) & (bestNode != NULL))
        {
          count = rand_next15() % 6;
          while (count > 0)
          {
            if (bestNode->next != NULL)
              bestNode = bestNode->next;
            else
              bestNode = bestGroup->f7C;
            count -= 1;
          }
        }
        ctl->target = bestNode;
        ctl->timer = 0;
      } else {
        ctl->timer++;
      }
      cam = *(Cam **)(stream_state + 0x7cd6);
      cam->flags &= 0xFF77;
      cam->f118 = ctl->target->pos.x;
      cam->f11c = ctl->target->pos.y;
      cam->f120 = ctl->target->pos.z;
      cam->f124 = playerPos.x;
      cam->f128 = playerPos.y;
      cam->f12c = playerPos.z;
      cam->f108 = 0;
      if (*(u16 *)(*(char **)(stream_state + 0x32F2) + 0xE) == 1) {
        cam->f114 = 0.5f;
      } else {
        cam->f114 = 1.0f;
      }
    }
  }
  streamSetCurrent(*(void **)(stream_state + 0x7CD6));
}
