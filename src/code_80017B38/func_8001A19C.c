#include "common.h"

typedef s32 M2C_UNK;
extern volatile f32 gVtxScale[];
#define gVtxScale (*gVtxScale)
extern volatile f32 uv_scale;
extern volatile f32 gTrackWidthScale;
extern s32 gRebaseWordBase;
extern s32 gOrderState;
void rebaseWords(void *, s32, s32);

/* Per-frame update for an animated object: advances its timer at 0x24 by the
   global step, scales its position fields (0x18, 0x1A, 0x1C, 0x1E, 0x20, 0x22)
   by the vertex/UV scale factors, then runs the sub-object update at 0x28. */
void animObjUpdate(void *obj) {
    s32 rebaseStride;
    s32 rebaseBase;
    s32 *timer;
    s16 *fld18;
    s16 *fld1c;
    s16 *fld1a;
    s16 *fld1e;
    s16 *fld20;
    s16 *fld22;
    s16 t22;
    f32 scale8;
    f32 val22;
    timer = (s32 *)((s8 *)obj + 0x24);
    *timer += *(s32 *)((s8 *)&gOrderState + 0x6E9C);
    fld18 = (s16 *)((s8 *)obj + 0x18);
    fld1c = (s16 *)((s8 *)obj + 0x1C);
    fld1a = (s16 *)((s8 *)obj + 0x1A);
    fld1e = (s16 *)((s8 *)obj + 0x1E);
    fld20 = (s16 *)((s8 *)obj + 0x20);
    fld22 = (s16 *)((s8 *)obj + 0x22);
    *fld18 = (s16)(s32)((f32)*fld18 * gVtxScale);
    *fld1c = (s16)(s32)((f32)*fld1c * gVtxScale);
    *fld1a = (s16)(s32)((f32)*fld1a * uv_scale);
    *fld1e = (s16)(s32)((f32)*fld1e * uv_scale);
    *fld20 = (s16)(s32)((f32)*fld20 * gTrackWidthScale);
    t22 = *fld22;
    scale8 = gTrackWidthScale;
    val22 = (f32)t22 * scale8;
    rebaseBase = gRebaseWordBase;
    rebaseStride = 2;
    *fld22 = (s16)(s32)val22;
    rebaseWords((s8 *)obj + 0x28, rebaseStride, rebaseBase);
}
