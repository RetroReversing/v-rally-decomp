#include "common.h"

void clearWordAtPtr();
extern s32 D_800A2500;

/* Closes the audio system if it is open: runs clearWordAtPtr and clears the open flag. */
void alClose(void) {
    if (D_800A2500 != 0) {
        clearWordAtPtr();
        D_800A2500 = 0;
    }
}
