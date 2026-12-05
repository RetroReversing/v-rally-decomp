#include "common.h"

/* Clears the flag byte at obj+0xB0 and passes val back unchanged. */
s32 clearObjectFlagB0(u8 *obj, s32 val) {
    *(s8 *)(obj + 0xB0) = 0;
    return val;
}
