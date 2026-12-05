#include "common.h"

/* Clears the byte flag at +0xC6 of obj and passes value through. */ /* Clears the byte at +0xC6 of obj and returns value unchanged. */ s32 clearObjByteC6Return(void *obj, s32 result) {
    *(u8 *)((u8 *)obj + 0xC6) = 0;
    return result;
}
