#include "common.h"

/* Sets the mode field (offset 0x20) of the sub-object at obj+0x48 to 8. */
void setSubObjectMode(void *obj) {
    s32 *sub = *(s32 **)((s8 *)obj + 0x48);
    sub[8] = 8;
}
