#include "common.h"

extern int gStreamMainSaved;
extern int gStreamMain;

/* Swaps the saved stream-main value (gStreamMainSaved) with the current gStreamMain. */
/* Swaps the saved stream-main value with the current gStreamMain. */ void swapStreamMainSaved(void)
{
    s32 prev;

    prev = gStreamMainSaved;
    gStreamMainSaved = (s32) gStreamMain;
    gStreamMain = prev;
}
