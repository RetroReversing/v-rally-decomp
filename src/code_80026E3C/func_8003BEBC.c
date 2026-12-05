#include "common.h"

extern int gTimerEffectBusy;
s32 queueVoiceRecordWithLevel(s32);
s32 spriteAdvanceStage(void *);
extern s32 gIntroActive;
extern s32 gPadFlags;
extern void *gRaceCtx;
extern char gOrderState[];
extern char stream_state[];

typedef struct Sprite {
  u8 pad00[0x70];
  s16 offX;
  s16 offY;
  u8 pad74[4];
  u16 timer;
  s16 kind;
  u8 pad7C[4];
  s32 flags;
  u8 pad84[0xF];
  u8 fade;
  u8 pad94[4];
  u16 scale;
  u16 scaleOut;
  u8 pad9C[8];
  void *desc;
} Sprite;

/* Per-frame update for a sprite. While the sprite is armed and the game is not paused, it
 * counts down its timer (flag bit 4 marks a pending tick). When the timer runs out, the slot
 * is released. Otherwise it grows or shrinks its scale (kind 3 is the slow path) and recentres
 * the sprite by half its size. If the sprite is not armed, flag bit 4 is set. */
void spriteUpdateFrame(Sprite *sprite)
{
  f32 scaleInv;
  f32 offX;
  f32 offY;
  s32 newFlags;
  u16 timer;
  void *tex;
  if (((*((s32 *) (((char *) (*((void **) (stream_state + 0x7CD6)))) + 0x24))) != 0) && ((*((u8 *) (((char *) gRaceCtx) + 0x384))) == 0))
  {
    if (!(gPadFlags & 2))
    {
      timer = sprite->timer;
      sprite->flags = (s32) ((sprite->flags) & (~4));
      if (timer != 0)
      {
        sprite->timer = (u16) (timer - 1);
        sprite->flags = (s32) ((sprite->flags) | 4);
        if ((sprite->timer) == 0)
        {
          if (gTimerEffectBusy == 0)
          {
            queueVoiceRecordWithLevel((((u8 *) sprite)[0x7B] + 7) & 0xFF);
            gTimerEffectBusy = 4;
            gIntroActive = 0;
          }
          newFlags = (sprite->flags) & (~4);
          goto flagsDone;
        }
      }
      else
      {
        if ((sprite->kind) == 3)
        {
          sprite->scale -= 0x20;
        }
        else
        {
          sprite->scale = (sprite->scale) + 0x20;
        }
        sprite->fade = (u8) ((sprite->fade) - 4);
        if ((sprite->kind) == 3)
        {
          if (((s16) (sprite->scale)) < 0x201)
          {
            spriteAdvanceStage(sprite);
          }
        }
        else
          if (((s16) (sprite->scale)) >= 0x400)
        {
          spriteAdvanceStage(sprite);
          if ((sprite->kind) == 3)
          {
            sprite->scale = 0x400;
          }
          else
          {
            sprite->scale = 0x100;
          }
        }
        scaleInv = 1024.0f;
        scaleInv = scaleInv / ((f32) ((s16) (sprite->scale)));
        tex = *(*((void ***) (((char *) (*((void **) (((char *) sprite) + 0xA4)))) + 4)));
        {
        f32 w = (f32) (*((u16 *) (((char *) tex) + 6)));
        offX = scaleInv * w;
        }
        offY = (f32) (*((u16 *) (((char *) tex) + 8)));
        scaleInv = scaleInv * offY;
        offX *= 0.5f;
        scaleInv *= 0.5f;
        offY = scaleInv;
        sprite->scaleOut = *((volatile s16 *) (&sprite->scale));
        sprite->offX = -offX;
        sprite->offY = -offY;
      }
    }
  }
  else
  {
    newFlags = (sprite->flags) | 4;
    flagsDone:
    sprite->flags = newFlags;

  }
}
