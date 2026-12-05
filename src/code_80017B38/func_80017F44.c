#include "common.h"

extern f32 gVtxScale;
extern f32 uv_scale;
extern f32 gTrackWidthScale;

/* Scales the three words of the record that `*recRef` points to: word 0 by gVtxScale,
 * word 4 by uv_scale and word 8 by gTrackWidthScale, truncating each back to an integer. */
void scaleTrackRecord(void **recRef) {
    void *rec;

    rec = *recRef;
    *(s32 *)((s8 *)rec + 0) = (s32) ((f32) *(s32 *)((s8 *)rec + 0) * gVtxScale);
    *(s32 *)((s8 *)rec + 4) = (s32) ((f32) *(s32 *)((s8 *)rec + 4) * uv_scale);
    *(s32 *)((s8 *)rec + 8) = (s32) ((f32) *(s32 *)((s8 *)rec + 8) * gTrackWidthScale);
}
