#include "common.h"

void leagueSetFlag14(void *league);
extern void *gSelectState;
extern char stream_state[];

/* Clears the select-state byte at +0x245, flags the current league's entry at +0x14, and returns the
 * value at +0x20 of the league table + 0x15. */
/* Clears the select-state byte at +0x245, flags the league entry at +0x14, and returns the stream sub-struct slot index plus 0x15. */ s32 selectClearStateGetSlot(void)
{
    *(s8 *)((s8 *)gSelectState + 0x245) = 0;
    leagueSetFlag14(*(void **)(stream_state + 0x325A));
    return *(u16 *)(*(s8 **)(stream_state + 0x32F2) + 0x20) + 0x15;
}
