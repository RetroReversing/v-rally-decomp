#include "common.h"

extern int gStreamMain;
extern int gStreamMainSaved;
s32 streamFreeObject();

/* Frees the two stream objects (gStreamMain and gStreamMainSaved) if the main one is set.
 * Clears both globals and returns 1 when something was freed, 0 otherwise. */
/* Frees the main stream object and its sub-stream object if the main one is set; returns 1 when something was freed. */ s32 streamFreeMainPair(void) {
    s32 wasFreed;

    wasFreed = 0;
    if (gStreamMain != 0) {
        streamFreeObject(gStreamMain);
        gStreamMain = 0;
        streamFreeObject(gStreamMainSaved);
        wasFreed = 1;
        gStreamMainSaved = 0;
    }
    return wasFreed;
}
