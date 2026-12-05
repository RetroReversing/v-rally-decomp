#include "common.h"

s32 resetGameStateEntry();
s32 saveRaceToPak();
s32 releaseSelectStreamEntry();
extern void *gSceneSlot0;
extern s16 gSelectOffsetX;
extern s16 gSelectOffsetY;
extern u16 gSelectSavedX;
extern u16 gSelectSavedY;
extern void *gSelectState;

/* Resets the select screen's view state: clears gSelectOffsetX/0372, copies the scene slot's
   fields at +4 and +6 into gSelectSavedX/0376, runs the reset at resetGameStateEntry, marks the
   select state's entry at +0x2BD as unset (-1), then saves the race and releases the
   select buffer. */
/* Resets the select screen's view state: clears the view offsets, saves the scene slot's position, resets the game-state entry, marks the select entry unset, then saves the race and releases the select stream entry. */ void resetSelectView(void) {
    gSelectOffsetX = 0;
    gSelectOffsetY = 0;
    gSelectSavedX = *(u16 *)((char *)gSceneSlot0 + 4);
    gSelectSavedY = *(u16 *)((char *)gSceneSlot0 + 6);
    resetGameStateEntry();
    *(s8 *)((char *)gSelectState + 0x2BD) = -1;
    saveRaceToPak();
    releaseSelectStreamEntry();
}
