#include "common.h"

void mat3x3MulQ12(void *a, void *b, void *c);
void mat3_mul_vec3_q12(void *a, s32 *b, s32 *c);

/* Composes two Q12 transforms: the 3x3 rotation part is multiplied out, and the
   translation (words 5..7) becomes rotation * src translation + dst translation. */
void composeTransformQ12(s32 *rotXf, s32 *srcXf, s32 *dstXf)
{
    s32 srcTrans[3];
    s32 rotTrans[3];

    mat3x3MulQ12(rotXf, srcXf, dstXf);
    srcTrans[0] = srcXf[5];
    srcTrans[1] = srcXf[6];
    srcTrans[2] = srcXf[7];
    mat3_mul_vec3_q12(rotXf, srcTrans, rotTrans);
    dstXf[5] = rotTrans[0] + rotXf[5];
    dstXf[6] = rotTrans[1] + rotXf[6];
    dstXf[7] = rotTrans[2] + rotXf[7];
}
