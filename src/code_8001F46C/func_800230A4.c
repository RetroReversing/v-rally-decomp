#include "common.h"

s32 streamReleaseHead();

/* Runs the stream head entry callbacks with no arguments. */
void streamReleaseHeadNoArgs(void)
{
    streamReleaseHead();
}
