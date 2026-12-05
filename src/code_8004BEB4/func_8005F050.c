#include "common.h"

extern float gSpeedAccum;
void rampFloatToOne(int a, float *b);
void voicesSetIdleValue(int a);

/* Clamps the ratio in gSpeedAccum to 0..1 (rampFloatToOne), then passes it to voicesSetIdleValue scaled to 0..112. Returns 0. The first argument is unused. */
/* Clamps gSpeedAccum to 0..1 (rampFloatToOne), then passes it to voicesSetIdleValue scaled to 0..112. Returns 0; the first argument is unused. */ int voicesSetIdleFromSpeed(int unused) {
    float *speedRatio = &gSpeedAccum;
    rampFloatToOne(unused, speedRatio);
    voicesSetIdleValue((int)(*speedRatio * 112.0f));
    return 0;
}
