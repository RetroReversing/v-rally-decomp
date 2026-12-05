#include "common.h"

extern s32 D_800D065C;
extern u8 stream_state[];
extern s32 gDriveLastLimit;
extern s32 gSnapIndex;
extern u8 gSnapSpeedTable[];
extern volatile unsigned long getObjectSpeed(void);
typedef struct 
{
  u8 pad[0x60];
  void *motion;
  u8 p[8];
  void *cfg;
  u8 q[0x1C];
  void *state;
} A;
typedef struct 
{
  void *root;
  u8 p[8];
  s32 index;
  s32 value;
  u8 q[8];
  s32 limit;
} B;
typedef struct 
{
  u8 p0;
  u8 flags;
  u8 status;
  u8 result;
  u8 lo;
  u8 hi;
} C;

/* Drive/brake controller for one frame. Reads the speed and motion mode,
 * computes the target speed from the track table (or the reverse-gear
 * target when the mode is 3), and writes the throttle (c->lo) or brake
 * (c->hi) with a rate limit. Stores the boost counter back to the motion
 * block. */
void updateDriveController(A *ctx, B *track, C *ctrl)
{
  s32 speed = getObjectSpeed();
  s32 cfgMode;
  unsigned int reqSpeed;
  s32 target;
  s32 maxVal;
  int threshold;
  s32 rate;
  s32 boost;
  s32 mode;
  s32 rev;
  s32 delta;
  s32 minVal;
  void *st = ctx->state;
  void *motion = ctx->motion;
  void *cfg = ctx->cfg;
  maxVal = *((s32 *) (((u8 *) st) + 0x578));
  rate = *((s32 *) (((u8 *) st) + 0x57C));
  boost = *((s32 *) (((u8 *) motion) + 0x170));
  mode = *((s32 *) (((u8 *) motion) + 0x160));
  rev = *((s32 *) (((u8 *) motion) + 0x164));
  threshold = 1800;
  cfgMode = *((s32 *) (((u8 *) cfg) + 0x34));
  if (boost)
  {
    rate = 255;
    maxVal = 12000;
    boost--;
  }
  if (cfgMode < 50)
  {
    if (mode == 3)
    {
      goto special;
    }
    target = track->value;
    if (track->limit < 30)
    {
      target = 12000;
    }
    {
      u8 *trackTbl = *((u8 **) (((u8 *) track->root) + 0x78));
      u8 trackCount = trackTbl[27];
      if ((trackCount && (track->index < trackCount)) && (((s32) (*((u16 *) (trackTbl + 24)))) < target))
      {
        target = *((u16 *) (trackTbl + 24));
      }
    }
    minVal = *((s32 *) (gSnapSpeedTable + (gSnapIndex * 24)));
    reqSpeed = target;
    if (reqSpeed < minVal)
    {
      target = minVal;
    }
    if (target > maxVal)
    {
      target = maxVal;
    }
    *(s32 *)((stream_state + 0x10000) + 0x3AE) = target;
    gDriveLastLimit = track->limit;
    delta = target - __builtin_abs(speed);
    if (speed < threshold)
    {
      rate = 255;
    }
    if (rate < delta)
    {
      delta = rate;
    }
    else
      if (delta < (-rate))
    {
      delta = -rate;
    }
    if (delta > 0)
    {
      ctrl->lo = delta;
      ctrl->hi = 0;
      ctrl->flags &= 239;
    }
    else
    {
      ctrl->lo = 0;
      ctrl->hi = -delta;
    }
    goto done;
    special:
    target = (rev == 3) ? (-2000) : 0;
    delta = target - speed;

    if (delta > 255)
    {
      delta = 255;
    }
    else
      if (delta < (-255))
    {
      delta = -255;
    }
    if (delta >= 0)
    {
      ctrl->lo = 0;
      ctrl->hi = 255;
      ctrl->flags |= 16;
    }
    else
    {
      ctrl->lo = -delta;
      ctrl->hi = 0;
    }
  }
  else
  {
    ctrl->lo = 0;
  }
  done:
  ctrl->status = ctrl->status | ~ctrl->flags | 16;

  ctrl->result = ctrl->flags & ctrl->status;
  *((s32 *) (((u8 *) ctx->motion) + 0x170)) = boost;
}
