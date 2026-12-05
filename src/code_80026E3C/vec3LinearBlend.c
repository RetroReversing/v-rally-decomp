#include "common.h"

typedef struct Vec3S32 { s32 x, y, z; } Vec3S32;

/* Linear blend of two 3-component integer vectors: out = a * scaleA + b * scaleB, per component. */
/* Linear blend of two 3-component integer vectors: result = vecA * weightA + vecB * weightB, per component. */ void vec3LinearBlend(void *vecA, void *vecB, s32 weightA, s32 weightB, void *result) {
    ((Vec3S32 *) result)->x = (s32) ((((Vec3S32 *) vecA)->x * weightA) + (((Vec3S32 *) vecB)->x * weightB));
    ((Vec3S32 *) result)->y = (s32) ((((Vec3S32 *) vecA)->y * weightA) + (((Vec3S32 *) vecB)->y * weightB));
    ((Vec3S32 *) result)->z = (s32) ((((Vec3S32 *) vecA)->z * weightA) + (((Vec3S32 *) vecB)->z * weightB));
}
