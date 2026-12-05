#include "common.h"

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

M2C_UNK selectResetText();
extern void *gSelectState;
extern s8 gSelectMode;
extern M2C_UNK setLeagueResultSlots;
extern M2C_UNK selectDrawPercentLabel;

/* Resets the select text, clears gSelectMode, and installs the two handler
 * pointers (setLeagueResultSlots, selectDrawPercentLabel) in the select state at +0x288/+0x28C. */
s32 InitSelectHandlers(void) {
    selectResetText();
    gSelectMode = 0;
    M2C_FIELD(gSelectState, M2C_UNK **, 0x288) = &setLeagueResultSlots;
    M2C_FIELD(gSelectState, M2C_UNK **, 0x28C) = &selectDrawPercentLabel;
    return 0;
}
