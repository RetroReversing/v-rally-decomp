#include "common.h"

/* Clears the byte at offset 0xCE of obj and returns value unchanged. */
/* Clears the byte flag at +0xCE of obj and passes value through. */ s32 clearObjByteCEReturn(void *obj, s32 result) {
    *(s8 *)((s8 *)obj + 0xCE) = 0;
    return result;
}
