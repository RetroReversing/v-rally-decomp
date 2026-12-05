#include "common.h"

s32 objBuildWorldMatrix();
s32 mat4TransformPoint(void *, f32, s32, f32, f32 *, f32 *, s32 *);
s32 angle_atan2_thunk();
s32 vec3_normalize_fixed();
s32 guMtxIdentF();

/* Computes the view values for one object. Builds its world matrix, takes the
 * direction from its position to the point at 0x124/0x12C, and derives the yaw
 * (view+0x10) from that direction, the pitch (view+0x7C, clamped to +-500) and
 * the heading (view+0x88) from the negated heading field. */
void objComputeViewAngles(void *obj, void *view)
{
    struct
    {
        s32 matrix[12];
        f32 translate[4];
    } mtx;
    s32 pos[4];
    int zeroIdx;
    char *posZPtr;
    f32 tilt;
    float dx;
    f32 tiltB;
    u32 sp78;
    f32 tiltBScaled;
    f32 dxF;
    f32 dzF;
    s32 xi;
    s32 zi;

    guMtxIdentF(mtx.matrix);
    mtx.translate[0] = *((f32 *) (((char *) obj) + 0x118));
    mtx.translate[1] = *((f32 *) (((char *) obj) + 0x11C));
    mtx.translate[2] = *((f32 *) (((char *) obj) + 0x120));
    objBuildWorldMatrix(0, obj + 0x38, mtx.matrix);
    *((s32 *) (((char *) view) + 0x88)) = (s32) (((s32) (-(*((f32 *) (((char *) obj) - -0x108))))) & 0xFFF);
    dx = (*((f32 *) (((char *) obj) + 0x124))) - (*((f32 *) (((char *) obj) + 0x118)));
    dxF = dx;
    posZPtr = ((char *) obj) + 0x12C;
    dzF = *((f32 *) posZPtr);
    dzF = dzF - (*((f32 *) (((char *) obj) + 0x120)));
    pos[1] = 0;
    xi = (s32) dxF;
    zi = (s32) dzF;
    zeroIdx = 0;
    pos[zeroIdx] = xi;
    pos[2] = zi;
    vec3_normalize_fixed(&pos[zeroIdx], &pos[0]);
    {
        f32 fb = (f32) pos[2];
        mat4TransformPoint(obj + 0xB8, (f32) pos[zeroIdx], zeroIdx,
        fb, &tilt, &tiltB, &sp78);
    }
    tilt *= 114.0f;
    tiltBScaled = tiltB; tiltBScaled = (tiltB = tiltBScaled * 114.0f);
    if (tiltBScaled < (-500.0f))
    {
        tiltB = -500.0f;
    }
    if (tiltB > 500.0f)
    {
        tiltB = 500.0f;
    }
    *((s32 *) (((char *) view) + 0x7C)) = (s32) tiltB;
    *((s16 *) (((char *) view) + 0x10)) = (s16) (-(((angle_atan2_thunk(zi, xi) * 2) / 3) & 0xFFF));
}
