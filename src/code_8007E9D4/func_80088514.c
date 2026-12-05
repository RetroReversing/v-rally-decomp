#include "common.h"

typedef struct {
  u8 p0[8];
  u32 endTime;
  u8 p1[0x80];
  u32 time;
  u8 p2[0x25];
  u8 level;
  u8 p3[0x16];
  u8 step;
  u8 p4[4];
  u8 accum;
  u8 dir;
} VoiceRamp;

/* Runs a volume ramp: each pass adds the step to the accumulator, carries whole 64-step units
 * into the level (rising or falling by the direction flag, clamped to 0..0x7F), and stops once
 * the time counter reaches the end time. */
void voiceVolumeRampStep(VoiceRamp *r)
{
    u32 accum;
    u32 carry;
    u32 level;
    do
    {
        accum = r->accum + r->step;
        r->time += 0x100;
        if (accum < 0x40U)
        {
            r->accum = accum;
        }
        else
        {
            r->accum = accum & 0x3F;
            accum = accum >> 6;
            if (r->dir == 0)
            {
                carry = r->level + accum;
                r->level = carry;
                if (((carry & 0xFF)) >= 0x80U)
                {
                    r->level = 0x7FU;
                    r->dir = 1U;
                }
            }
            else
            {
                level = r->level - accum;
                r->level = level;
                level &= 0xFF;
                if ((level >= 0x80U) | (level == 0))
                {
                    r->level = 0U;
                    r->dir = 0U;
                }
            }
        }
    }
    while (r->time < r->endTime);
}
