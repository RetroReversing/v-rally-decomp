#include "common.h"

typedef struct { u8 b[8]; } NodePos;
typedef struct { u8 pad[6]; u16 count; } AnimFrame;
typedef struct { AnimFrame *frame; } AnimTrack;
typedef struct { u8 pad[4]; AnimTrack *track; } AnimRef;
typedef struct {
  u8 pad0[0xC];
  AnimRef *anim;
  u8 pad10[4];
  s16 slotOffset;
  u8 pad16[6];
  s16 slotScale;
  u8 pad1E[0x50 - 0x1E];
} Item;
typedef struct { NodePos pos; u16 anchorX; u8 pad[0x2C - 0xA]; Item *cur; } Node;
typedef struct { u8 b[0x178]; Node *node; } GameObj;
typedef struct { u8 pad[4]; u16 base; u8 pad6[0x24 - 6]; Item *listA; Item *listB; } SpriteSeg;
extern GameObj *gCamera;
extern u32 gFrameCounter;
extern void viewport_build_dl(void *, s32, s32, s32);

/* Draws one segment of a sprite: picks the item list by gFrameCounter, moves the camera
 * node to the target's position, and sets its current item to three consecutive items
 * starting where the offset falls. Each item is drawn with viewport_build_dl. */
void spriteDrawSegment(void *sprite, SpriteSeg *src, GameObj *target, s32 scale)
{
  NodePos savedPos;
  Node *camNode = gCamera->node;
  Item *frames;
  Item *item;
  s32 offset;
  s32 index;
  s32 prod;
  s32 count;

  if (gFrameCounter & 1) {
    frames = src->listA;
  } else {
    frames = src->listB;
  }
  savedPos = gCamera->node->pos;
  gCamera->node->pos = target->node->pos;
  count = frames->anim->track->frame->count;
  offset = (s16) (src->base + target->node->anchorX);
  index = offset / count;
  prod = index * count;
  frames[index].slotScale = scale * 4;
  frames[index].slotOffset = (prod - offset) * 4;
  camNode->cur = item = &frames[index];
  viewport_build_dl(gCamera->node, 0, 0, 1);
  count = item->anim->track->frame->count;
  {
    s32 rem = offset - prod;
    item[1].slotScale = scale * 4;
    item[1].slotOffset = (count - rem) * 4;
    camNode->cur = &frames[index + 1];
    viewport_build_dl(gCamera->node, 0, 0, 1);
    count = item[1].anim->track->frame->count;
    item[2].slotOffset = (count * 2 - rem) * 4;
  }
  item[2].slotScale = scale * 4;
  camNode->cur = &frames[index + 2];
  viewport_build_dl(gCamera->node, 0, 0, 1);
  gCamera->node->pos = target->node->pos;
}
