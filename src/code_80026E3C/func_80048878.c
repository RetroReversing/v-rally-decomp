#include "common.h"

typedef struct { u8 pad[8]; u16 count; } AnimFrame;
typedef struct { AnimFrame *frame; } AnimTrack;
typedef struct { u8 pad[4]; AnimTrack *track; } AnimRef;
typedef struct { u8 pad[0xC]; AnimRef *anim; } Item;
typedef struct { u8 pad[0xA]; s16 x; u8 padC[2]; s16 y; } Box;
typedef struct { u8 pad[0x178]; Box *box; } GameObj;
typedef struct {
  u8 pad0[0xC];
  u8 seg0[4];
  u16 angle;
  u8 pad12[2];
  s32 angle_step;
  s32 offset_a;
  u8 pad1C[0x14];
  Item *left_item;
  u8 pad34[0x10];
  u8 seg1[4];
  s16 angle2;
  u8 pad4A[0x1E];
  Item *right_item;
  u8 pad6C[0x10];
  s32 offset_b;
} Sprite;
void spriteDrawSegment(void *, void *, void *, s32, s32);
void drawPanelFill(s32, s32, void *, void *);

/* Advances the sprite's angle (a full turn is 0x1000 units, stored as 0x600 steps)
   and draws its two segments: seg0 at the object's left edge, seg1 placed after it
   using the frame counts of the two attached items. */
void drawSpriteSegments(GameObj *obj, Sprite *s)
{
  s16 angle;
  s32 offset;
  s32 leftWidth;
  s32 rightWidth;
  s32 width;
  void *seg0Ptr;

  angle = s->angle + s->angle_step;
  if (angle < 0) angle += 0x1000;
  angle = (angle * 0x600) / 0x1000;
  s->angle = angle;
  s->angle2 = angle;
  offset = -s->offset_b - s->offset_a;
  rightWidth = s->right_item->anim->track->frame->count;
  leftWidth = s->left_item->anim->track->frame->count;
  seg0Ptr = s->seg0;
  spriteDrawSegment(s, seg0Ptr, obj, obj->box->x + offset, 0);
  if (offset != 0)
    drawPanelFill(obj->box->x, offset, seg0Ptr, obj);
  {
    void *seg1Ptr = s->seg1;
    spriteDrawSegment(s, seg1Ptr, obj, obj->box->x + offset + leftWidth, 0);
    width = offset + leftWidth + rightWidth;
    if (width < 0) width = 0;
    drawPanelFill(obj->box->x + width, obj->box->y, seg1Ptr, obj);
  }
}
