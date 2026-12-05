#include "common.h"

/* Clears the flag byte at 0xCD and the word at 0x64 of obj, then returns arg (pass-through). */
/* Clears the flag byte at +0xCD and the word at +0x64 of obj, then returns value unchanged. */ s32 objClearFlagAndCounter(void *obj, s32 value) {
    *(s8 *)((s8 *)obj + 0xCD) = 0;
    *(s32 *)((s8 *)obj + 0x64) = 0;
    return value;
}
