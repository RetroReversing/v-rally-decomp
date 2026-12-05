#include "common.h"

extern s32 gSnapIndex;

/* Stores the s32 value at offset 0x90 of obj into gSnapIndex. */
/* Copies the snap index stored at +0x90 of obj into the global gSnapIndex. */ void snapIndexFromObj(void *obj) {
    gSnapIndex = *(s32 *)((u8 *)obj + 0x90);
}
