#include "common.h"

void padInitRumblePak4(void);
void resetOrderSlots(void);

/* Reset audio/subsystem and initialize controller slots */
/* Starts the rumble-pak init for pad 4, then resets the order slots; always returns 0. */ s32 resetPadAndOrderSlots(void) {
    padInitRumblePak4();
    resetOrderSlots();
    return 0;
}
