#include "common.h"

s32 *mat3_transform_vec(s16 *, s16 *, s32 *);

/* Transforms a vector by a 3x3 matrix; returns the output pointer. */
s32 *transformVecByMat3(s16 *matrix, s16 *vec, s32 *out)
{
    return mat3_transform_vec(matrix, vec, out);
}
