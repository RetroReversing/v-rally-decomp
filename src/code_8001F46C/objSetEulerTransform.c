#include "common.h"

s32 mat3x3FromEuler();

/* Sets an object's transform: writes the three angles (as s16 copies) to a
   local array, builds the rotation matrix into the object's matrix block at
   +0x40, then stores the three position words at +0x54. */
/* Converts the object's Euler angles to a rotation matrix stored at +0x40 of its transform block, then copies the three position words to +0x54. */ void objSetEulerTransform(void *obj, s32 *pos, s32 *angles) {
    s16 eulerAngles[3];
    s32 *posSrc;
    u32 i;
    void *matrix;

    matrix = *(void **)((char *)obj + 0x30);
    eulerAngles[0] = angles[0];
    posSrc = pos;
    eulerAngles[1] = angles[1];
    eulerAngles[2] = angles[2];
    matrix += 0x40;
    mat3x3FromEuler(eulerAngles, matrix);
    i = 0;
    do {
        *(s32 *)((char *)matrix + 0x14) = *posSrc;
        posSrc += 1;
        i += 1;
        matrix += 4;
    } while (i < 3U);
}
