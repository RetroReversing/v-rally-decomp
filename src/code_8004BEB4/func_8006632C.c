#include "common.h"

s32 select_arm_if_clear(void);
s32 select_request_reset(s32, s32);
s32 select_reset_all(s32, s32);
extern s8 gStreamPhase;

/* Restarts the stream: resets the two subsystems, marks the stream phase as
 * active (1), then runs the second reset. Always returns 1. */
/* Restarts the stream: resets the select state, marks gStreamPhase active, then requests a second reset. Always returns 1. */ s32 restartStream(s32 resetArg0, s32 resetArg1) {
    select_arm_if_clear();
    select_reset_all(resetArg0, resetArg1);
    gStreamPhase = 1;
    select_request_reset(0, 0);
    return 1;
}
