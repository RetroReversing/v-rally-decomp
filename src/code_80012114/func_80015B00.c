#include "common.h"

extern s16 gRaceStartParam;
extern s32 D_8009BBB8;
extern s16 D_8009CEBC;
extern s32 stream_state;

/* Resets the stream's pending-state globals and copies the saved value (D_8009BBB8) into stream_state. */
void streamResetPendingState(void) {
    D_8009CEBC = 0x1C;
    gRaceStartParam = 0;
    *(s32 *)((s8 *)&stream_state + 0x7DA6) = D_8009BBB8;
}
