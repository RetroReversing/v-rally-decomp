#include "common.h"

s32 getObjectSpeed();
s16 track_sample_lookup(void *obj, s32 index, void *out);

/* Picks a sample index bias from the object speed (faster, larger bias: 2, 3, 4 or 5),
 * then looks up the track sample at baseIndex + bias. unusedArg is ignored. */
void aiLookupTrackSampleBySpeed(s32 unusedArg, void *track, s32 baseIndex, void *out) {
    s32 speed;
    s32 bias;

    speed = getObjectSpeed();
    bias = (-(speed >= 0x1388) & 5) | 4;
    if (speed < 0xBB8) {
        bias = 3;
    }
    if (speed < 0x3E8) {
        bias = 2;
    }
    track_sample_lookup(track, baseIndex + bias, out);
}
