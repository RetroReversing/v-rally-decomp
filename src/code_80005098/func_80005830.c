#include "common.h"

/* Stores value at offset 0x2C of obj. */
/* Stores value into the s32 field at obj+0x2C. */ void objSetWord2C(void *obj, s32 value) {
    *(s32 *)((s8 *)obj + 0x2C) = value;
}
