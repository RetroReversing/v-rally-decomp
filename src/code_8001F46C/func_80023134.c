#include "common.h"

s32 mat3x3FromEuler();

/* Copies three s16 values from vec_in into a local, passes it with the object's
 * sub-block at +0x40 to mat3x3FromEuler, then stores three s32 values from
 * vals into that block at +0x14. The object's pointer at +0x5C holds the block. */
/* Copies three s16 Euler angles from angles into a local, builds the rotation matrix into the object's sub-block at +0x40 via mat3x3FromEuler, then stores three s32 values from vals into that block at +0x14. The object's pointer at +0x5C holds the block. */ void objSetEulerMatrix(void *obj, s32 *vals, s32 *angles) {
    s16 angles16[3];
    s32 *src;
    u32 i;
    void *block;

    block = *(void **)((char *)obj + 0x5C);
    angles16[0] = angles[0];
    src = vals;
    angles16[1] = angles[1];
    angles16[2] = angles[2];
    block += 0x40;
    mat3x3FromEuler(angles16, block);
    i = 0;
    do {
        *(s32 *)((char *)block + 0x14) = *src;
        src += 1;
        i += 1;
        block += 4;
    } while (i < 3U);
}
