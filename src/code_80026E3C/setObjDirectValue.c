#include "common.h"

s32 named_entry_set_value(void **list, u8 *name, s32 value);
extern u8 gDirectEntryName[];

/* If the object's flag at +0x24 is set, sets the named entry at +0x28 to value. */
/* If the object's enable flag (+0x24) is set, stores value in its "direct" named entry at +0x28. */ void setObjDirectValue(void *obj, s32 value) {
    if (*(s32 *)((u8 *)obj + 0x24) != 0) {
        named_entry_set_value((void **)((u8 *)obj + 0x28), gDirectEntryName, value);
    }
}
