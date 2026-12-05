#include "common.h"

s32 voiceAllocRequest(s32);
s32 voiceSetVolumeByKey(s32, s32);
extern s32 gSoundState;

/* Requests a voice for the sound state's entry at +0x1A4 and sets its volume to 0x30. */
/* Requests a voice for the sound state's entry at +0x1A4 and sets that voice's volume to 0x30. */ void soundAllocDefaultVoice(void) {
    voiceAllocRequest(gSoundState + 0x1A4);
    voiceSetVolumeByKey(gSoundState + 0x1A4, 0x30);
}
