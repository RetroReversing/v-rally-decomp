#include "common.h"

/* Clears the s32 at offset 0x7C of obj and returns the value passed in. */
/* Clears the s32 field at obj+0x7C and returns value unchanged, so callers can use it in a return chain. */ s32 objClearWord7CAndReturn(void *obj, s32 value) {
    *(s32 *)((s8 *)obj + 0x7C) = 0;
    return value;
}
