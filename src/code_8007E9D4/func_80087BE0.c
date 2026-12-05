#include "common.h"

extern f64 gStreamByteScale;

/* Reads three bytes from src: the first goes to obj+0xAE, the second to obj+0xCD,
 * and the third, scaled by gStreamByteScale, to the float at obj+0x1C. Returns src
 * advanced past the three bytes. */
/* Reads three bytes from the stream at cursor: the first goes to obj+0xAE, the second to obj+0xCD, and the third, scaled by gStreamByteScale, to the float at obj+0x1C. Returns the cursor advanced past the three bytes. */ void *objStreamReadParams(void *obj, u8 *cursor) {
    *(u8 *)((char *)obj + 0xAE) = cursor[0];
    cursor++;
    *(u8 *)((char *)obj + 0xCD) = cursor[0];
    cursor++;
    *(f32 *)((char *)obj + 0x1C) = (f64)(f32)cursor[0] * gStreamByteScale;
    return cursor + 1;
}
