#include "common.h"

typedef struct Ent89 { u32 mask; s8 type; u8 pad5[3]; s32 val; } Ent89;
typedef struct Node89 { u32 pad0; Ent89 *subs; u8 count; u8 active; u8 padA[2]; } Node89;
typedef struct Obj89 { u8 pad0[8]; Node89 *nodes; u8 padC; u8 base; u8 cur; } Obj89;
typedef struct Res89 { u8 pad0[0x14]; u8 f14; } Res89;

void sound_voice_request_default(void);
void soundAllocDefaultVoice(void);
void soundRequestVoiceIfPending(void);

/* Walks the entry table for the events in eventMask: runs the matching callbacks,
 * follows the node chain for type-1 entries, and records the first usable value
 * in *outValue. Sets *readyFlag when a result is ready. Returns the selected value, or -1. */
s16 eventTableDispatch(Obj89 *eventObj, Ent89 *entry, u32 eventMask, u8 entryCount, s16 *outValue, u8 *readyFlag, Res89 *resultObj, s32 curIndex)
{
    u8 gotCamera = 0;
    u8 gotCameraAlt = 0;
    u8 gotValue = 0;
    u8 gotValueAlt = 0;
    s32 selected = -1;
    u8 doneFlag;
    u8 calledFlag;
    u8 i;
    u8 j;
    Ent89 *chainEntry;
    Node89 *chainNode;
    s32 (*callback)(s32, s32);
    s32 callbackRet;
    s32 chainMask;
    s8 entryType;
    s32 skipCheck;

    *outValue = selected;
    *readyFlag = 0;
    resultObj->f14 = 0;
    doneFlag = 0;
    calledFlag = 0;
    for (i = 0; i < entryCount; i++, entry++) {
        if (!(entry->mask & eventMask)) {
            continue;
        }
        *readyFlag |= 1;
        if (!calledFlag) {
            if (entry->mask == 1) {
                calledFlag = 1;
                sound_voice_request_default();
            } else if (entry->mask == 2) {
                calledFlag = 1;
                soundAllocDefaultVoice();
            } else if (entry->mask != 0x10000) {
                calledFlag = 1;
                soundRequestVoiceIfPending();
            }
        }
        entryType = entry->type;
        if (entryType == 0 && !doneFlag) {
#ifdef PORT
            callback = (s32 (*)(s32, s32))(uintptr_t)entry->val;
#else
            callback = (s32 (*)(s32, s32))entry->val;
#endif
            callbackRet = -1;
            if (callback != 0) {
                if (gotCamera) {
                    callbackRet = callback(-2, 0);
                } else if (gotCameraAlt) {
                    callbackRet = callback(-1, 0);
                } else {
                    callbackRet = callback(curIndex, curIndex - eventObj->base);
                }
            }
            if (resultObj->f14) {
                *readyFlag = 1;
                selected = callbackRet;
            }
        } else if (entryType == 1) {
            chainMask = entry->mask;
            chainEntry = entry;
            for (;;) {
                chainNode = &eventObj->nodes[chainEntry->val - eventObj->base];
                if (chainNode->active) {
                    if (chainNode != &eventObj->nodes[eventObj->cur - eventObj->base]) {
                        selected = chainEntry->val;
                        gotValueAlt = 1;
                    } else {
                        doneFlag = 1;
                        *readyFlag = 0;
                    }
                    break;
                }
                for (j = 0; j < chainNode->count; j++) {
                    if ((chainNode->subs[j].mask & chainMask) && chainNode->subs[j].type == 1) {
                        break;
                    }
                }
                if (j == chainNode->count) {
                    doneFlag = 1;
                    *readyFlag = 0;
                    break;
                }
                chainEntry = &chainNode->subs[j];
            }
        } else if (entry->type == 2 && !(skipCheck = gotValueAlt | (entry->val == -1)) && !gotValue) {
            if (entry->mask & 0x10000) {
                gotCameraAlt = 1;
            } else if (entry->mask & 0x20) {
                gotCamera = 1;
            }
            gotValue = 1;
            *outValue = entry->val;
        }
    }
    return selected;
}
