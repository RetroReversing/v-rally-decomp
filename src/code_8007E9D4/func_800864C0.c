#include "common.h"

typedef s32 M2C_UNK;
s32 voicesMarkActive(void);
s32 MusSetMasterVolume(s32, s32);
extern s32 (*gMusShutdownHook)(void);

/* Music shutdown step: runs the driver hook, mutes master volume, then calls voicesMarkActive. */
/* Music shutdown step: runs the gMusShutdownHook driver callback, mutes master volume, then calls voicesMarkActive. */ void musShutdownStep(void)
{
    gMusShutdownHook();
    MusSetMasterVolume(3, 0);
    voicesMarkActive();
}
