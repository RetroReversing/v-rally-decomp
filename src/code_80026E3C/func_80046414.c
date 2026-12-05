#include "common.h"

void voice_queue_add_slot(s32 index);

/* Picks a stream index from a sound event kind and a mode, then starts it. Mode 1 and mode 2
 * each map kinds 0..2 to a stream; a few other kinds map to a single stream or are ignored. */
void soundEventStartStream(s32 eventKind, s32 mode)
{
    if (mode == 1) {
        if (eventKind == 1) goto s6;
        if (eventKind == 0) goto s2;
        if (eventKind == 2) goto s4;
        return;
    s2:
        eventKind = 2;
        goto call;
    }
    if (mode == 2) {
        if (eventKind == 1) goto s5;
        if (eventKind == 0) goto s1;
        if (eventKind == mode) goto s3;
        return;
    }
    if (eventKind == 6) {
        if (mode != 8) return;
        eventKind = 0x12;
        goto call;
    }
    if (eventKind != 3) return;
    eventKind = 0;
    goto call;
s6: eventKind = 6; goto call;
s4: eventKind = 4; goto call;
s5: eventKind = 5; goto call;
s1: eventKind = 1; goto call;
s3: eventKind = 3;
call:
    voice_queue_add_slot(eventKind);
}
