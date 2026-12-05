#include "common.h"

extern char D_800A6FA0[];
extern char D_800A6FA4[];
void emptyAssertHook(void *, void *, s32);
s32 si_busy();

/* Writes `value` to the uncached address `addr` (SI/PIF space). Reports a misaligned address first, then fails with -1 while SI is busy. */
s32 siWriteWordChecked(s32 addr, s32 value) {
    if (addr & 3) {
        emptyAssertHook(D_800A6FA0, D_800A6FA4, 0x34);
    }
    if (si_busy() != 0) {
        return -1;
    }
#ifdef PORT
    *(s32 *)(uintptr_t)(u32)(addr | 0xA0000000) = value;
#else
    *(s32 *)(addr | 0xA0000000) = value;
#endif
    return 0;
}
