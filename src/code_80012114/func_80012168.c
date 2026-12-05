#include "common.h"

void voiceLoadChannelState(int a, int b, int c);
/* Loads voice channel state for table entry `table` at the fixed channel index 4. */
void voiceLoadFixedChannel(int state, int table) { voiceLoadChannelState(state, table, 4); }
