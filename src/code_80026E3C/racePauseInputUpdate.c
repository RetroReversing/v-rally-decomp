#include "common.h"

extern s32 gPadFlags;
extern u8 *gRaceCtx;
extern u8 *gRecords;
extern s32 gCamera;
extern u8 D_800C8120;
extern s32 findObjectById(s32);
extern void drawOrthoOverlay(void);
extern s32 input_get_buttons(s32);
extern void input_clear_flags(u8, s32);
extern void MusSetMasterVolume(s32, s32);
extern void controllerUpdatePortSlots(void);

/* Per-frame pause and input handling: clears the per-slot results, takes the pause-button
 * state, polls every input slot and records the first one that requests a pause, then
 * starts or stops pause mode from gPadFlags. */
void racePauseInputUpdate(void) {
    s32 results[4];
    s32 buttons;
    s32 anyButtons;
    u32 slot;
    s32 pad[0];

    slot = 0;
    {s32 *q = results;
    do {
        *q = 0;
        slot++;
        q++;
    } while (slot < 4);
    }
    {u8 *state = gRaceCtx; u8 *input = gRecords;
    u8 paused;
    u8 btn;
    paused = state[0x384];
    btn = input[0xF];
    if (paused) {
        gCamera = findObjectById((btn << 1) + 2);
        drawOrthoOverlay();
    }
    }
    anyButtons=0;
    for(slot=0;slot<*(u16*)(gRecords+0xE);slot++){
        buttons=input_get_buttons(slot&255);
        results[slot]=buttons;
        if(buttons){
            anyButtons=buttons;
            if(!gRaceCtx[0x384] && (anyButtons&0x1000)){
                gRaceCtx[0x382]=slot;
                break;
            }
        }
    }
    if (!(gPadFlags & 0x200)) {
        if (gRaceCtx[0x384] == 0 &&
            (anyButtons & 0x1000) &&
            (gPadFlags & 1) &&
            *(u16 *)(gRecords + 0x1E) != 8) {
            input_clear_flags(gRaceCtx[0x382], 0x8000);
            gRaceCtx[0x384] = 1;
            MusSetMasterVolume(3, 0);
            gPadFlags &= ~0x4000;
            controllerUpdatePortSlots();
        }
    } else {
        input_clear_flags(0, anyButtons);
        if (!(gPadFlags & 1)) {
            gPadFlags &= ~0x200;
            D_800C8120 = 0;
        }
    }
}
