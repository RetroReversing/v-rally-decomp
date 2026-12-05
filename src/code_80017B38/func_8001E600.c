#include "common.h"

extern void *D_800C607C;

/* Sets the flag at +0x2E of the global block to 1 and stores half of src->+0x90 at +0x2F. */
/* Sets the ready flag at +0x2E of the global block to 1 and stores half of source's +0x90 word at +0x2F. */ void globalBlockSetFlagAndHalf(void *source) {
    *(s8 *)((s8 *)D_800C607C + 0x2E) = 1;
    *(s8 *)((s8 *)D_800C607C + 0x2F) = (s8)((s32)*(s32 *)((s8 *)source + 0x90) / 2);
}
