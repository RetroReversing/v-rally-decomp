#include "common.h"

/* Always returns 1 (true). Called by stream_start_check. */
/* Always returns TRUE; called by stream_start_check as an always-ready check. */ s32 streamStartAlwaysReady(void) {
    return 1;
}
