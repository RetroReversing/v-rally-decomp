#include "common.h"

/* Reads three big-endian 16-bit values from the stream at data. Y and Z are stored as offsets
 * from base_y and base_z (and mark those axes dirty); the X value is added to base_x and returned. */
s32 decodePosStream(PosStreamObj *obj, u8 *data)
{
    s32 lo_x, offs, hi_x, lo_y, hi_y, lo_z, hi_z;

    lo_x = *data++;
    hi_x = *data++;
    hi_y = *data++;
    lo_y = *data++;
    obj->dirty_y = 1;
    offs = hi_y << 8;
    offs += lo_y;
    obj->pos_y = obj->base_y + offs;
    hi_z = *data++;
    lo_z = *data++;
    offs = hi_z << 8;
    offs += lo_z;
    obj->dirty_z = 1;
    obj->pos_z = obj->base_z + offs;
    lo_x <<= 8;
    lo_x += hi_x;
    return obj->base_x + lo_x;
}
