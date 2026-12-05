#include "common.h"

extern char stream_state[];
extern char gOrderState[];
extern char gGameState[];
extern char D_15DB10[];
extern char D_BB9470[];
void streamReleaseEntry();
void entityListDestroy();
void soundResetState();
void drainCallbackList();
void streamFreeMainPair();
void scene_teardown();
void race_ctx_free();
void reset_owner_slots();
void nodeListRunCallbacks();
void heapReleaseBlock();
void freeNodeList();
void runEntryCommands();
void resetAndBuildEntryTable();
void heap_free_stub();

/* Shuts down the game subsystems in turn, passing each the handle it holds in stream_state
 * or gOrderState. Last, rebuilds the stream entry table over the block from D_15DB10 up to D_BB9470. */
void gameShutdownSubsystems(void)
{
  streamReleaseEntry(*((s32 *) (stream_state + 0x103B2)));
  streamReleaseEntry(*((s32 *) (stream_state + 0x103B6)));
  heap_free_stub(*((s32 *) (stream_state + 0x103BA)));
  heap_free_stub(*((s32 *) (gOrderState + 0x72F8)));
  soundResetState();
  entityListDestroy();
  drainCallbackList();
  streamFreeMainPair();
  scene_teardown();
  race_ctx_free();
  reset_owner_slots();
  nodeListRunCallbacks(*((s32 *) (gOrderState + 0x87F0)));
  heapReleaseBlock(*((s32 *) (gOrderState + 0x87F0)));
  freeNodeList(*((s32 *) (stream_state + 0x80C6)));
  runEntryCommands(gGameState + 0x6BD0, 0);
  resetAndBuildEntryTable(D_15DB10, D_BB9470 - D_15DB10, 1);
}
