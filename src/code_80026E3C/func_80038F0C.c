#include "common.h"

extern u8 gNextItemSlotIdx;
extern void *gLeague;
extern s32 gSoundState;
s32 voiceAllocRequest(s32);
s32 voiceSetVolumeByKey(s32, s32);

/* Requests a voice at gSoundState+0x1B0 and sets its volume to 0x30 when gNextItemSlotIdx is set or gLeague's s16 at +2 is nonzero. */
/* Queues a voice request in the sound state at +0x1B0 and sets its volume to 0x30 when a pending item slot or league flag is set. */ void soundRequestVoiceIfPending(void)
{
    if ((gNextItemSlotIdx != 0) || (((s16 *) gLeague)[1] != 0)) {
        voiceAllocRequest(gSoundState + 0x1B0);
        voiceSetVolumeByKey(gSoundState + 0x1B0, 0x30);
    }
}
