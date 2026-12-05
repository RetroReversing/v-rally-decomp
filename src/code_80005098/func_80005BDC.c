#include "common.h"

/* Copies the four 16-bit words of a 8-byte record from src to dst. Returns 1. */
/* Copies the four 16-bit words of an 8-byte record from srcRec to dstRec; returns 1. */ s32 copyRecord8(void *dstRec, void *srcRec)
{
    u16 *dstWords = (u16 *)dstRec;
    u16 *srcWords = (u16 *)srcRec;
    dstWords[0] = (u16) srcWords[0];
    dstWords[1] = (u16) srcWords[1];
    dstWords[2] = (u16) srcWords[2];
    dstWords[3] = (u16) srcWords[3];
    return 1;
}
