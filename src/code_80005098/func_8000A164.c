#include "common.h"

s32 order_state_reset_frees();
s32 releaseSavedStreamBlocks();
/* Runs the order-state reset followed by the stream-state reset. */
/* Runs the order-state reset followed by the stream-state reset. */ void orderAndStreamReset(void) { order_state_reset_frees(); releaseSavedStreamBlocks(); }
