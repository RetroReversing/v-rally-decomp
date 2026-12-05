#include "common.h"

extern f64 gPosDeltaScale;

/* Reads one signed byte from `cursor`, scales it by gPosDeltaScale, and updates the
 * object's position at +0x2C from the change since the last delta (kept at +0x88).
 * Returns the cursor advanced past the byte. */
/* Reads one signed byte from the stream at cursor, scales it by gPosDeltaScale, and moves obj's position (+0x2C) by the change since the last delta (kept at +0x88). Returns the cursor advanced past the byte. */ void *posStreamReadDelta(void *obj, u8 *cursor)
{
    s32 delta8;
    f32 newDelta;
    f32 newPos;

    delta8 = *cursor;
    cursor++;
    if (delta8 & 0x80) {
        delta8 |= ~0xFF;
    }
    newDelta = (f32)((f64)(f32)delta8 * gPosDeltaScale);
    newPos = (*(f32 *)((char *)obj + 0x2C) - *(f32 *)((char *)obj + 0x88)) + newDelta;
    *(f32 *)((char *)obj + 0x88) = newDelta;
    *(f32 *)((char *)obj + 0x2C) = newPos;
    return cursor;
}
