#include "common.h"

typedef struct RampState
{
  u8 p0[8];
  s32 elapsed;
  u8 p1[0x30];
  s32 start_time;
  u8 p2[0x10];
  s32 end_time;
  f32 rate_a;
  f32 rate_b;
  f32 rate_c;
  s32 scale;
  u8 p3[0x53];
  u8 interval;
  u8 base_a;
  u8 base_b;
  u8 base_c;
  u8 phase;
  u8 out;
  u8 timer;
  u8 limit_a;
  u8 limit_b;
  u8 limit_c;
  u8 p4[4];
  u8 saved_out;
} RampState;

/* Steps a four-phase fade ramp on the state at ramp. The timer counts down one tick per call,
 * and when it reaches zero the phase advances and the output value (out) is recomputed:
 * phase 1 ramps up from base_a, phase 2 ramps from base_b, phase 3 holds, and phase 4 ramps
 * back down to 0 from saved_out. Once elapsed passes end_time, phase 4 starts. */
void stepFadeRamp(RampState *ramp)
{
  u8 phase;
  int progress;
  f32 amount;
  f32 rate;
  f32 progressF;
  if ((((u32) ramp->elapsed) >= ((u32) ramp->end_time)) && (ramp->phase < 4U))
  {
    ramp->phase = 4;
    ramp->timer = 1;
    ramp->saved_out = ramp->out;
  }
  ramp->timer--;
  if (ramp->timer)
  {
    return;
  }
  phase = ramp->phase;
  ramp->timer = ramp->interval;
  if (1)
  {
    switch (phase)
    {
      case 1:
        progress = (s32) (((((u32) (ramp->elapsed - ramp->start_time)) >> 8) * ((u32) ramp->scale)) >> 10);
        if (progress < ramp->limit_a)
      {
        progressF = (f32) progress;
        rate = ramp->rate_a;
        ramp->out = ramp->base_a + ((s32) (rate * progressF));
      }
      else
      {
        ramp->phase = phase + 1;
        ramp->out = ramp->base_b;
      }
        break;

      case 2:
        progress = (s32) ((((((u32) (ramp->elapsed - ramp->start_time)) >> 8) - ramp->limit_a) * ((u32) ramp->scale)) >> 10);
        if (progress < ramp->limit_b)
      {
        ;
        ramp->out = ramp->base_b + ((s32) (ramp->rate_b * ((f32) progress)));
      }
      else
      {
        ramp->phase = phase + 1;
        ramp->out = ramp->base_c;
      }
        break;

      case 3:
        break;

      case 4:
        progress = (s32) (((((u32) (ramp->elapsed - ramp->end_time)) >> 8) * ((u32) ramp->scale)) >> 10);
        if (progress < ramp->limit_c)
      {
        ;
        amount = ramp->rate_c * (f32)progress;
        ramp->out = ramp->saved_out - (s32)(amount * (f32)ramp->saved_out);
      }
      else
      {
        ramp->phase = phase + 1;
        ramp->out = 0;
      }
        break;

    }

  }
}
