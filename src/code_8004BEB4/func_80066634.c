#include "common.h"

typedef s32 M2C_UNK;
M2C_UNK league_set_hook(s32, s32, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK league_set_hook_entry(s32, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
extern void *gSelectState;
extern s32 gLeague;
extern M2C_UNK selectInitForStreamMode;
extern M2C_UNK select_init_screen;
extern M2C_UNK drawCurrentSelectEntry;
extern M2C_UNK select_advance_named_slot;
extern M2C_UNK select_refresh_upper_slot;
extern M2C_UNK select_flags_state_enter;
extern M2C_UNK selectScreenReinit;
extern M2C_UNK selectResetFromStream;
extern M2C_UNK selectToggleRecordFlag;
extern M2C_UNK toggle_selected_record;
extern M2C_UNK toggle_selected_record_2;
extern M2C_UNK select_toggle_record_flag;
extern M2C_UNK validateNameEntry;
extern M2C_UNK select_anim_step;
extern M2C_UNK updateSelectBlink;
extern M2C_UNK updateNameEntryLetter;
extern M2C_UNK selectScreenStep;
extern M2C_UNK selectOpenRecordSlot;
extern M2C_UNK select_init_entry_handlers;
extern M2C_UNK select_reset_group0;
extern M2C_UNK selectSyncAndApply;
extern M2C_UNK select_clear_group0;
extern M2C_UNK select_step_next_named_slot;
extern M2C_UNK select_step_upper_slot;
extern M2C_UNK hudDecSlotTileCount;
extern M2C_UNK hudBumpSlotTile;
extern M2C_UNK hudSlotCacheUpdate;
extern M2C_UNK selectFlushStreamRecord;
extern M2C_UNK select_mark_pending;
extern M2C_UNK stream_slot_store_packed;
extern M2C_UNK selectSetHandlers;
extern M2C_UNK selectApplyTileOrder;
extern M2C_UNK selectSetRecord;
extern M2C_UNK resetSelectSlotAssign;

/* Registers the handlers for the script/event table at gLeague: each call
 * binds one handler to a (group, slot) pair; the loop registers the eight
 * per-group handlers for groups 0x12..0x19. Also clears the state flags at
 * gSelectState and stores the two dispatch callbacks at +0x288 and +0x28C. */
/* Registers the select-screen event handlers on the gLeague hook table for each (group, slot) pair and stores the screen dispatch callbacks in gSelectState. */ void registerSelectHooks(void) {
    s32 unusedA1;
    s32 group;
    u8 i;

    *(s8 *)((s8 *)gSelectState + 0x245) = 0;
    league_set_hook(gLeague, 0, 0x10, &selectSetRecord);
    league_set_hook(gLeague, 1, 0x10, &selectSetRecord);
    league_set_hook(gLeague, 2, 0x10, &validateNameEntry);
    league_set_hook(gLeague, 3, 0x10, &select_init_entry_handlers);
    league_set_hook(gLeague, 4, 0x10, &selectInitForStreamMode);
    league_set_hook_entry(gLeague, 0, 0x20, &selectInitForStreamMode);
    league_set_hook(gLeague, 5, 4, &select_refresh_upper_slot);
    league_set_hook(gLeague, 5, 8, &select_advance_named_slot);
    league_set_hook(gLeague, 6, 0x10, &selectSetHandlers);
    league_set_hook(gLeague, 7, 0x10, &select_flags_state_enter);
    league_set_hook(gLeague, 8, 0x10, &resetSelectSlotAssign);
    league_set_hook_entry(gLeague, 1, 0x20, &resetSelectSlotAssign);
    league_set_hook(gLeague, 0x1C, 4, &selectToggleRecordFlag);
    league_set_hook(gLeague, 0x1C, 8, &selectToggleRecordFlag);
    league_set_hook(gLeague, 0x1D, 4, &toggle_selected_record);
    league_set_hook(gLeague, 0x1D, 8, &toggle_selected_record);
    league_set_hook(gLeague, 0x1E, 4, &toggle_selected_record_2);
    league_set_hook(gLeague, 0x1E, 8, &toggle_selected_record_2);
    league_set_hook(gLeague, 0x1F, 8, &select_toggle_record_flag);
    league_set_hook(gLeague, 0x1F, 4, &select_toggle_record_flag);
    league_set_hook(gLeague, 0x20, 0x10, &selectResetFromStream);
    league_set_hook_entry(gLeague, 5, 0x20, &selectResetFromStream);
    league_set_hook(gLeague, 9, 8, &select_anim_step);
    league_set_hook(gLeague, 9, 4, &updateSelectBlink);
    league_set_hook(gLeague, 9, 0x10, &updateNameEntryLetter);
    league_set_hook(gLeague, 9, 0x20, &selectScreenStep);
    league_set_hook(gLeague, 0xB, 0x10, &selectOpenRecordSlot);
    league_set_hook(gLeague, 0xA, 0x10, &selectScreenReinit);
    i = 0;
    do {
        league_set_hook(gLeague, (group = (u16)(i + 0x11)), 4, &hudDecSlotTileCount);
        i += 1;
        league_set_hook(gLeague, group, 8, &hudBumpSlotTile);
        league_set_hook(gLeague, group, 1, &hudSlotCacheUpdate);
        league_set_hook(gLeague, group, 2, &hudSlotCacheUpdate);
    } while ((u32) (i & 0xFF) < 8U);
    league_set_hook(gLeague, 0x19, 4, &selectFlushStreamRecord);
    league_set_hook(gLeague, 0x19, 8, &select_mark_pending);
    league_set_hook(gLeague, 0x1B, 0x10, &stream_slot_store_packed);
    league_set_hook(gLeague, 0x1A, 0x10, &selectApplyTileOrder);
    league_set_hook(gLeague, 0xC, 4, &select_step_upper_slot);
    league_set_hook(gLeague, 0xC, 8, &select_step_next_named_slot);
    league_set_hook(gLeague, 0xC, 0x10, &select_reset_group0);
    league_set_hook(gLeague, 0xD, 0x10, &validateNameEntry);
    league_set_hook(gLeague, 0xE, 0x10, &selectScreenReinit);
    league_set_hook(gLeague, 0xF, 0x10, &select_clear_group0);
    league_set_hook(gLeague, 0x10, 0x10, &selectSyncAndApply);
    league_set_hook_entry(gLeague, 3, 0x20, &selectScreenReinit);
    *(s8 *)((s8 *)gSelectState + 0x228) = 0;
    *(M2C_UNK **)((s8 *)gSelectState + 0x288) = &select_init_screen;
    *(M2C_UNK **)((s8 *)gSelectState + 0x28C) = &drawCurrentSelectEntry;
}
