#include "common.h"

/* Marks the byte at offset 0xAF of obj as 1 and returns the value passed in. */
/* Sets the flag byte at offset 0xAF of obj to 1, then returns value unchanged. */ s32 objMarkFlagAndReturn(void *obj, s32 value) {
    *(s8 *)((s8 *)obj + 0xAF) = 1;
    return value;
}
