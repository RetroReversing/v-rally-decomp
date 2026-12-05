#include "common.h"

extern char *gControllerInputContext;

/* Counts the four controller ports whose status byte (stride 4, at +0xF) has bit 3 clear. */
/* Counts the four controller ports whose status byte (stride 4, at +0xF) has bit 3 clear. */ unsigned char countConnectedControllers(void)
{
    u8 count;
    s32 portIndex;

    count = 0;
    portIndex = 0;
    do {
        if ((gControllerInputContext[portIndex * 4 + 0xF] & 8) == 0) {
            count++;
        }
        portIndex++;
    } while (portIndex < 4);
    return count;
}
