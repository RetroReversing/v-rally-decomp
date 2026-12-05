#include "common.h"

/* Audio handler callback: when msg is 2, appends value to the list at +0x1C and bumps the count at +0x14. */
/* Audio handler callback: on message 2, appends value to the list at obj+0x1C and bumps the count at obj+0x14. */ s32 alObjListHandler(u8 *obj, s32 msg, s32 value) {
    s32 *items = *(s32 **)(obj + 0x1C);

    if (msg == 2) {
        s32 count = *(s32 *)(obj + 0x14);

        *(s32 *)(obj + 0x14) = count + 1;
        items[count] = value;
    }
    return 0;
}
