#include "common.h"

typedef struct V3 { s32 x; s32 y; s32 z; } V3;

/* Componentwise square: dst = src * src, for each of x, y and z. */
/* Componentwise square of a 3-vector of s32 values: dst = src * src for x, y and z. */ void vec3Square(V3 *src, V3 *dst)
{
    dst->x = src->x * src->x;
    dst->y = src->y * src->y;
    dst->z = src->z * src->z;
}
