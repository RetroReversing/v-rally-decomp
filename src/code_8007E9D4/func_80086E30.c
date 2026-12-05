#include "common.h"

extern s32 gVoiceCount;
typedef struct VoiceEntry { u8 pad[0x40]; s32 key; u8 pad44[100]; s16 value; u8 padB2[12]; u8 flag; u8 tail[0x79]; } VoiceEntry;

/* Looks up every voice whose key equals request->key (at +4) and sets its value to
 * `value` and its flag to 0xFF. Voice entries are 0x134 bytes apart. */
void voiceSetByKey(void *request, s16 value) {
    s32 pad[2];
    s32 count;
    s32 idx;
    VoiceEntry *voices;
    VoiceEntry *entry;

    count = gVoiceCount;
    voices = (VoiceEntry *)(*(u8 **)0x800b68f0);
    idx = 0;
    if (count > 0) {
        entry = (VoiceEntry *)((u8 *)voices);
        do {
            if (entry->key == *(s32 *)((u8 *)request + 4)) {
                entry->value = value;
                entry->flag = 0xFF;
            }
            count = gVoiceCount;
            idx++;
            entry = (VoiceEntry *)((u8 *)entry + 0x134);
        } while (idx < count);
    }
}
