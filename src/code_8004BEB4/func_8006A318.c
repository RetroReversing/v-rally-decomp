#include "common.h"

extern s32 D_800C8374,D_800B5B44,D_800AFA64;
extern u8 gStreamPhase,gStreamReady;
extern s8 D_8009BBBC;
extern s16 gSelectOffsetX,gSelectOffsetY;
extern u16 gSelectSavedX,gSelectSavedY;
extern u8 *gSceneSlot0,*gSelectState;
extern u8 gGameState[];
void freeNodeList();void runEntryCommands();void streamFreeObject();

/* Shuts down the pending work for the current state code (1 or 2), clears the
   related flags, then copies two timing words from gSceneSlot0 into gSelectSavedX/76
   and marks the select state as idle (-1). */
void select_shutdown_pending(void){
s32 state=gStreamPhase;
if(state==1)goto state1_cleanup;
if(state<2)goto copy_timing;
if(state!=2)goto copy_timing;
freeNodeList(D_800C8374);
runEntryCommands(gGameState+0x6BD0,0);
D_8009BBBC=0;
if(gStreamReady)streamFreeObject(D_800B5B44);
gStreamPhase=0;
gStreamReady=0;
goto clear_pending;
state1_cleanup:
freeNodeList(D_800C8374);
runEntryCommands(gGameState+0x6BD0,0);
if(gStreamReady)streamFreeObject(D_800B5B44);
gStreamReady=0;
D_8009BBBC=0;
clear_pending:
D_800AFA64=0;
copy_timing:
gSelectOffsetX=0;
gSelectOffsetY=0;
gSelectSavedX=*(u16 *)(gSceneSlot0+4);
gSelectSavedY=*(u16 *)(gSceneSlot0+6);
((s8 *)gSelectState)[0x2BD]=-1;
}
