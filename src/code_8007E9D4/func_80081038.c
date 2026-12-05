#include "common.h"

/* Stub predicate that always reports success (returns TRUE). Identical body to stubReturnSuccess and stubReturnTrueReady. */
/* Stub readiness predicate; always reports TRUE. Called by checkAllReady. */ s32 stubReturnTrueA(void) {
    return TRUE;
}
