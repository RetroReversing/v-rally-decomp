#include "common.h"

extern char gOrderState[];
s32 flag_test_bit0(void *flags);
s32 initAudioDriver(s32 musicVoices, s32 sfxVoices);

/* Initializes the audio system with 24 music and 36 sound effect voices
 * unless the flag at gOrderState+0x7378 bit 0 is already set. */
void initAudioIfNeeded(void) {
    if (flag_test_bit0(gOrderState + 0x7378) == 0) {
        initAudioDriver(0x18, 0x24);
    }
}
