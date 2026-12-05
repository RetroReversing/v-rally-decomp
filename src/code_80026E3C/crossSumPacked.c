#include "common.h"

/* Writes a 3-term cross-style sum of packed fixed-point values to *out: the high
 * halves of a, b and c are multiplied by the low halves of the other two. */
/* Stores twice the signed area of the triangle pointA/pointB/pointC, where each packed point holds x in the high 16 bits and y in the low 16 bits. */ void crossSumPacked(s32 pointA, s32 pointB, s32 pointC, s32 *areaOut) {
    *areaOut = ((pointA >> 16) * (s16)pointB) + ((pointB >> 16) * (s16)pointC) + ((pointC >> 16) * (s16)pointA)
         - ((pointA >> 16) * (s16)pointC) - ((pointB >> 16) * (s16)pointA) - ((pointC >> 16) * (s16)pointB);
}
