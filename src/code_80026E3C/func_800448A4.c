#include "common.h"

s32 carHeadingError();

#define CAR_FLAGS(car) (*(vs32 *)((char *)(car) + 0x14))

/* Sets flag 0x20 in the car's flags word (+0x14) while its heading error is between 0x501 and
 * 0xAFF, i.e. the car is facing away from the track. Flag 0x80 clears 0x20 again. */
void carUpdateOffTrackFlag(void *car)
{
    s32 flags;
    s32 newFlags;
    s32 headingErr;

    headingErr = carHeadingError();
    flags = ~0x20;
    if ((u32)(headingErr - 0x501) < 0x5FFU) {
        newFlags = CAR_FLAGS(car) | 0x20;
    } else {
        newFlags = flags & CAR_FLAGS(car);
    }
    CAR_FLAGS(car) = newFlags;
    flags = CAR_FLAGS(car);
    if (flags & 0x80) {
        CAR_FLAGS(car) = flags & ~0x20;
    }
}
