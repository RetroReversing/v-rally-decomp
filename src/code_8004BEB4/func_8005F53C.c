#include "common.h"

s32 selectResetText();
extern void *gSelectState;
extern s32 hudRefreshFrame;
extern s32 pushStreamFloatParams;

/* Resets the select screen text, then stores the two select callbacks in gSelectState. Returns 0. */
/* Resets the select screen text, then stores the two select callbacks in gSelectState. Returns 0. */ s32 selectResetAndSetCallbacks(void) {
    selectResetText();
    *(s32 **)((s8 *)gSelectState + 0x288) = &hudRefreshFrame;
    *(s32 **)((s8 *)gSelectState + 0x28C) = &pushStreamFloatParams;
    return 0;
}
