#include "common.h"

void vec3Cross(void *arg0, s32 *arg1, s32 *arg2);

/* Adds the step vector to the object body's position accumulator at +0x5C, then runs vec3Cross to
 * convert the step and adds the converted vector to the second accumulator at +0x70. */
void objAccumulateStep(u8 *object, void *arg1, s32 *step) {
    s32 converted[3];
    u8 *body;

    body = *(u8 **)(object + 0x58);
    *(s32 *)(body + 0x5C) += step[0];
    *(s32 *)(body + 0x60) += step[1];
    *(s32 *)(body + 0x64) += step[2];
    vec3Cross(arg1, step, converted);
    body = *(u8 **)(object + 0x58);
    *(s32 *)(body + 0x70) += converted[0];
    *(s32 *)(body + 0x74) += converted[1];
    *(s32 *)(body + 0x78) += converted[2];
}
