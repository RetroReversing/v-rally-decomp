#include "common.h"

/* Returns the speed word (offset 0x64) of the sub-object stored at obj+0x5C. */
s32 getObjectSpeed(u8 *obj) {
    return *(s32 *)((u8 *)*(void **)(obj + 0x5C) + 0x64);
}
