#include "common.h"

typedef s32 M2C_UNK;
M2C_UNK streamInitBuffers(s32, s32);
M2C_UNK sceneSwapSlots();
extern s32 gSceneSlot0;
extern s32 gSceneSlot1;

/* Swaps the two scene slots: streamInitBuffers takes the pair, then sceneSwapSlots finishes the swap. */
/* Hands the two scene slot buffers to the stream system (one-time init), then swaps the slots. */ void sceneStreamInitAndSwap(void) {
    streamInitBuffers(gSceneSlot0, gSceneSlot1);
    sceneSwapSlots();
}
