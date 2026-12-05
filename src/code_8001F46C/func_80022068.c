#include "common.h"

s32 carSetSoundVolume();

/* Sets a car's sound volume from a 0..100 percent: maps it into the car's min..max range,
 * stores it scaled by 32, copies it to the alternate block and sends it to the sound driver. */
void carSetVolumePercent(void *car, s32 percent)
{
    s32 maxVal;
    s32 minVal;
    void *carCfg;
    void *soundState;
    void *soundStateAlt;

    carCfg = *((void **) (((char *) car) + 0x80));
    maxVal = *((s32 *) (((char *) carCfg) + 0x18));
    minVal = *((s32 *) (((char *) carCfg) + 0x40));
    soundState = *((void **) (((char *) car) + 0x2C));
    *((s32 *) (((char *) soundState) + 0x50)) = (s32) (((percent * (maxVal - minVal)) / 100) + minVal);
    soundStateAlt = *((void **) (((char *) car) + 0x2C));
    *((s32 *) (((char *) soundStateAlt) + 0x50)) = (s32) ((*((s32 *) (((char *) soundStateAlt) + 0x50))) << 5);
    *((s32 *) (((char *) (*((void **) (((char *) car) + 0x58)))) + 0x50)) = (s32) (*((s32 *) (((char *) (*((void **) (((char *) car) + 0x2C)))) + 0x50)));
    *((s32 *) (((char *) (*((void **) (((char *) car) + 0x84)))) + 0x48)) = percent;
    carSetSoundVolume(car, *((s32 *) (((char *) (*((void **) (((char *) car) + 0x80)))) + 0x388)), soundState, minVal);
}
