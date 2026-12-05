#include "common.h"

s32 streamReleaseEntry();
extern void *gSelectState;

/* Releases the stream entry stored at gSelectState+0x1E4, if any, and clears the slot. */
/* Releases the stream handle stored in the select state at +0x1E4, if any, and clears the slot. */ void releaseSelectStreamEntry(void) {
    s32 streamHandle;

    streamHandle = *(s32 *)((char *)gSelectState + 0x1E4);
    if (streamHandle != 0) {
        streamReleaseEntry(streamHandle);
        *(s32 *)((char *)gSelectState + 0x1E4) = 0;
    }
}
