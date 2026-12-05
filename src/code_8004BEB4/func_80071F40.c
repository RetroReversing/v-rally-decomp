#include "common.h"

/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK buildLinkPacket();                            /* extern */
M2C_UNK saveRaceToPak();                            /* extern */
M2C_UNK select_screen_enter(M2C_UNK, M2C_UNK);            /* extern */
extern void *gSelectState;

/* Sets the save-pending flag in the select state, builds the link packet, saves the race, then enters the select screen. */ s32 select_save_and_enter(void) {
    M2C_FIELD(gSelectState, s8 *, 0x2BD) = 1;
    buildLinkPacket();
    saveRaceToPak();
    select_screen_enter(0, 0);
    return 0;
}
