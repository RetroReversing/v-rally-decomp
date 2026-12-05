#include "common.h"

extern char stream_state[];
void rampFloatToOne(int index, char *volume);

/* Ramps the volume float at stream_state+0x333A toward 1.0 for the given index; always returns 0. */
/* Ramps the select-screen volume float toward 1.0 for the given index; always returns 0. */ int rampSelectVolumeToOne(int index)
{
    rampFloatToOne(index, stream_state + 0x333A);
    return 0;
}
