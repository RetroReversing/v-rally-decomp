#include "common.h"

extern f32 gVtxScale;
extern f32 uv_scale;
extern f32 gTrackWidthScale;

/* Scales the three s32 values at +0, +4 and +8 of the record that *rec points
 * to: the first by gVtxScale, the second by uv_scale, the third by gTrackWidthScale. */
/* Scales the three s32 values at offsets 0, 4 and 8 of the record that *recordPtr points to by gVtxScale, uv_scale and gTrackWidthScale. */ void scaleRecordWithTrackScales(void **recordPtr) {
    void *record;

    record = *recordPtr;
    *(s32 *)((s8 *)record + 0) = (s32) ((f32) *(s32 *)((s8 *)record + 0) * gVtxScale);
    *(s32 *)((s8 *)record + 4) = (s32) ((f32) *(s32 *)((s8 *)record + 4) * uv_scale);
    *(s32 *)((s8 *)record + 8) = (s32) ((f32) *(s32 *)((s8 *)record + 8) * gTrackWidthScale);
}
