#include "common.h"

extern unsigned char gIntroTimerStep;
void update_camera(void *);
extern s32 gIntroActive;
extern s32 gPadFlags;
extern char stream_state[];

/* Per-frame intro update for one car. Unless pad flag 0x2 is held, the car's intro timer at
 * 0x60 advances by gIntroTimerStep (capped at 0x800). Once it reaches 0x321 the countdown
 * field at 0x6A ticks down; when it runs out, the car's sub-object at 0x6C is marked done and
 * gIntroActive is cleared. Then the shared camera update runs. */
void carUpdateIntroTimer(void *car)
{
  s32 introTime;
  s16 countdown;
  int countdownOff;
  f32 scale;
  u8 *playerObj;
  u8 *doneSub;
  s32 padBits;

  playerObj = *((u8 **) (0x7CD6 + stream_state));
  scale = 1.0f;
  padBits = gPadFlags;
  gIntroActive = 1;
  *((f32 *) (playerObj + 0x114)) = scale;
  if ((padBits & 2) == 0)
  {
    introTime = *((s32 *) (((u8 *) car) + 0x60));
    *((s32 *) (((u8 *) car) + 0x30)) = 6;
    if (introTime < 0x800)
    {
      *((s32 *) (((u8 *) car) + 0x60)) = introTime + (gIntroTimerStep * 12);
    }
    if ((*((s32 *) (((u8 *) car) + 0x60))) >= 0x321)
    {
      countdownOff = 0x6A;
      countdown = *((s16 *) (countdownOff + (int)car));
      if (countdown >= 0xA61)
      {
        *((s16 *) (((u8 *) car) + countdownOff)) = countdown - (gIntroTimerStep * 30);
      }
      else
      {
        doneSub = *((u8 **) (((u8 *) car) + 0x6C));
        gIntroActive = 0;
        *((s32 *) (doneSub + 8)) = 1;
      }
    }
  }
  update_camera(car);
}
