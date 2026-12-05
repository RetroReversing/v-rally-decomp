#include "common.h"

s32 select_copy_entry_label();
extern void *gSelectState;
extern s32 league_season_setup;
extern s32 updateSelectedMenuEntry;

/* Copies the entry label for the select screen, then stores the league_season_setup and
 * updateSelectedMenuEntry callbacks in gSelectState. Returns 1. */
s32 selectInitEntryCallbacks(void) {
    select_copy_entry_label();
    *(s32 **)((s8 *)gSelectState + 0x288) = &league_season_setup;
    *(s32 **)((s8 *)gSelectState + 0x28C) = &updateSelectedMenuEntry;
    return 1;
}
