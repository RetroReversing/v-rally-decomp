#include "common.h"

extern f32 gVtxScale;
extern f32 uv_scale;
extern f32 gTrackWidthScale;

/* Sets the vertex scale (and the second vertex scale gTrackWidthScale) from the object's word at +0x90, and the UV scale from +0xDC, both in 1/100 units. */
void objSetTexScales(void *arg0) {
    gVtxScale = (f32) *(s32 *)((char *)arg0 + 0x90) * 0.01f;
    gTrackWidthScale = (f32) *(s32 *)((char *)arg0 + 0x90) * 0.01f;
    uv_scale = (f32) *(s32 *)((char *)arg0 + 0xDC) * 0.01f;
}
