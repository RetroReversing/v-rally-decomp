#include "common.h"

extern float gSpeedAccum;
void clampAboveThreshold(int unused, float *value);
void voicesSetIdleValue(int value);

/* Clamps gSpeedAccum against the speed threshold, then sends it to the idle voices scaled by 112. Returns 0. */
int updateSpeedToVoices(int unused)
{
    float *speed = &gSpeedAccum;

    clampAboveThreshold(unused, speed);
    voicesSetIdleValue((int) (*speed * 112.0f));
    return 0;
}
