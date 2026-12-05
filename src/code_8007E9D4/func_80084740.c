#include "common.h"

s32 streamReadHeader();

/* Reads a stream header and returns it unchanged; the mask pass leaves the value as-is. */
/* Reads a stream header and returns it, or 0 when the header read is zero. */ s32 streamReadHeaderOrZero(void) {
    s32 hdr;
    s32 nonZeroMask;
    s32 out;

    hdr = streamReadHeader();
    nonZeroMask = hdr != 0;
    nonZeroMask = -nonZeroMask;
    out = hdr & nonZeroMask;
    return out;
}
