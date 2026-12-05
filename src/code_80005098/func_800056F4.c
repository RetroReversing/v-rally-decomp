#include "common.h"

/* Sets the s16 field at offset 0x14 of obj to value. */
/* Sets the s16 field at +0x14 of an object (used by createRectTracker). */ void setObjField14(void *obj, s16 value) {
    *(s16 *)((s8 *)obj + 0x14) = value;
}
