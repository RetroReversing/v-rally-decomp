#include "common.h"

s32 pad_port_disconnected();
s32 cont_port_is_connected(s32, s32);
s32 __osMotorAccess();
s32 osMotorInit();
extern s32 gControllerInputContext;
extern s32 (*D_800A1B80)();
extern char gOrderState[];

/* For each of the four controller channels that has a pak of type 2 (rumble),
 * initialise its motor pack and send the stop command three times. */
/* For each controller channel with a rumble pak (type 2), initialises its motor pack and sends the stop command three times. */ void initRumblePaks(void)
{
    s32 channel;
    s32 pakOffset;
    void *motorQueue;

    channel = 0;
    motorQueue = gOrderState + 0x5A38;
    (*D_800A1B80)();
    pakOffset = 0x18C;
    do
    {
        if ((pad_port_disconnected(channel) != 0) && (cont_port_is_connected(channel, 2) != 0))
        {
            osMotorInit(motorQueue, gControllerInputContext + pakOffset, channel);
            __osMotorAccess(gControllerInputContext + pakOffset, 0);
            osMotorInit(motorQueue, gControllerInputContext + pakOffset, channel);
            __osMotorAccess(gControllerInputContext + pakOffset, 0);
            osMotorInit(motorQueue, gControllerInputContext + pakOffset, channel);
            __osMotorAccess(gControllerInputContext + pakOffset, 0);
        }
        channel += 1;
        pakOffset += 0x68;
    }
    while (channel < 4);
}
