#include "common.h"

void select_set_entry_flag(s32, s32);
s32 leagueSetFlag14(s32);
extern void *gSelectState;
extern u8 stream_state[];

/* Clears selection entry 0 and the select state's byte at +0x24D, sets league flag 14 from the stream word at +0x325A, and returns the code at +0x32F2->+0x20 plus 0x15. */
/* Clears selection entry 0 and the select state flag, sets the league flag, and returns the base league hook id for the stream entries (stored at +0x32F2 plus 0x20, offset by 0x15). */ s32 selectResetAndGetBaseId(void) {
    select_set_entry_flag(0, 0);
    *(s8 *)((char *)gSelectState + 0x24D) = 0;
    leagueSetFlag14(*(s32 *)(stream_state + 0x325A));
    return *(u16 *)((char *)*(void **)(stream_state + 0x32F2) + 0x20) + 0x15;
}
