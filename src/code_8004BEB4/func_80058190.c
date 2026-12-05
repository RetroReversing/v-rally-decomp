#include "common.h"

extern void *gSelectState;

/* Copies the select-state byte from obj+0xDC and sets the select-state timer at 0x222:
 * 0 if obj has its flag at 0x90 set, otherwise 0xC0. */
/* Sets the select-state timer (0 if obj's flag at 0x90 is set, else 0xC0) and copies obj's value at 0xDC into the select-state byte. */ void updateSelectState(void *obj) {
    if (*(s32 *)((char *)obj + 0x90) != 0) {
        *(s16 *)((char *)gSelectState + 0x222) = 0;
    } else {
        *(s16 *)((char *)gSelectState + 0x222) = 0xC0;
    }
    *(s8 *)((char *)gSelectState + 0x24C) = (s8)*(s32 *)((char *)obj + 0xDC);
}
