#include "common.h"

/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK order_recv_msg();                            /* extern */
M2C_UNK streamOpenPath(void *, M2C_UNK *);           /* extern */
M2C_UNK start_track_voices(void *);                      /* extern */
M2C_UNK voicesSetIdleParams(M2C_UNK);                     /* extern */
M2C_UNK voicesSetIdleValue(s32);                         /* extern */
M2C_UNK league_set_hook(s32, s32, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK league_set_hook_entry(s32, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
extern s32 gRaceFlags;
extern void *gSelectState;
extern M2C_UNK D_800A5670;
extern u8 gOrderState[];
extern u8 stream_state[];
extern M2C_UNK select_menu_setup;
extern M2C_UNK selectInitDefaultItem;
extern M2C_UNK selectUpdateMenuFromRecords;
extern M2C_UNK selectAdvanceSlotMode;
extern M2C_UNK stepStreamSlot;
extern M2C_UNK slot_update_selection;
extern M2C_UNK selectReportState;
extern M2C_UNK selectDrawCountLabel;
extern M2C_UNK selectScreenReset;
extern M2C_UNK selectResetScreenState;
extern M2C_UNK select_install_callbacks;
extern M2C_UNK select_setup_slot;
extern M2C_UNK selectFindActiveBit;
extern M2C_UNK record_cycle_next_option;
extern M2C_UNK resetSelectState;
extern M2C_UNK select_state_reset;
extern M2C_UNK select_init_flags;
extern M2C_UNK select_reset_entries;
extern M2C_UNK selectResetToDefaults;
extern M2C_UNK select_exit_to_race;
extern M2C_UNK selectStartRound;
extern M2C_UNK cycleSelectToggle;
extern M2C_UNK selectStepStreamOption;
extern M2C_UNK stream_slot_select_prev;
extern M2C_UNK selectTickSlotTimer;
extern M2C_UNK raiseSelectSlotValue;
extern M2C_UNK stream_slot_advance;
extern M2C_UNK selectStepStreamSteps;
extern M2C_UNK selectAdvanceSlotCount;
extern M2C_UNK selectStepStreamEntry;
extern M2C_UNK select_pick_next_state;
extern M2C_UNK initCarSelectScreen;
extern M2C_UNK select_set_flag_return1;
extern M2C_UNK selectCountdownTick;
extern M2C_UNK select_state_init_hooks;
extern M2C_UNK selectSetupCurrentCar;
extern M2C_UNK selectAdvanceCounter;
extern M2C_UNK selectAdvanceSubItem;
extern M2C_UNK advanceResultsSlot;
extern M2C_UNK selectUpdateRecordTexture;

extern s32 gLeague;
extern u16 gRoomCount;
/* Sets up the track-select screen: starts the order stream once, clears select-state flags and registers the league hook table that routes each menu event to its handler. */ /* Sets up the track-select screen: starts the order stream once, clears select-state flags and registers the league hook table that routes each menu event to its handler. */ void select_screen_init(void) {
    u8 unused_pad[16];
    u32 slot_i;
    u32 slot_j;
    void *order_stream;
    void *sel;

    if (!(gRaceFlags & 0x40)) {
        gRaceFlags |= 0x40;
        voicesSetIdleParams(1);
        order_recv_msg();
        order_stream = gOrderState + 0x5558;
        streamOpenPath(order_stream, &D_800A5670);
        start_track_voices(order_stream);
        voicesSetIdleValue((s32) (M2C_FIELD(stream_state, f32 *, 0x3332) * 112.0f));
    }
    sel = gSelectState;
    M2C_FIELD(M2C_FIELD(stream_state, void **, 0x32F2), s16 *, 0x1E) = 0;
    M2C_FIELD(sel, s8 *, 0x245) = 0;
    M2C_FIELD(gSelectState, s8 *, 0x23B) = 0;
    M2C_FIELD(gSelectState, s8 *, 0x23A) = 0;
    M2C_FIELD(gSelectState, s8 *, 0x228) = 0;
    league_set_hook(gLeague, 0, 0x10, &select_state_init_hooks);
    league_set_hook(gLeague, 4, 0x10, &select_install_callbacks);
    league_set_hook(gLeague, 1, 0x10, &selectInitDefaultItem);
    league_set_hook(gLeague, 2, 8, &selectAdvanceSlotMode);
    league_set_hook(gLeague, 2, 4, &stepStreamSlot);
    league_set_hook(gLeague, 3, 8, &slot_update_selection);
    league_set_hook(gLeague, 3, 4, &selectReportState);
    league_set_hook(gLeague, 5, 0x10, &select_menu_setup);
    league_set_hook_entry(gLeague, 0, 0x20, &select_menu_setup);
    slot_i = 0;
    if (gRoomCount != 0) {
        do {
            league_set_hook(gLeague, (slot_i + 6) & 0xFFFF, 0x10, &select_setup_slot);
            slot_i += 1;
        } while (slot_i < (u16) gRoomCount);
    }
    league_set_hook(gLeague, 0xE, 2, &record_cycle_next_option);
    league_set_hook(gLeague, 0xE, 1, &selectFindActiveBit);
    league_set_hook(gLeague, 0xE, 0x20, &select_state_reset);
    league_set_hook_entry(gLeague, 1, 0x20, &selectResetScreenState);
    slot_j = 0;
    if (gRoomCount != 0) {
        do {
            league_set_hook(gLeague, (slot_j + 0xF) & 0xFFFF, 0x10, &select_setup_slot);
            slot_j += 1;
        } while (slot_j < (u16) gRoomCount);
    }
    league_set_hook(gLeague, 0x17, 2, &record_cycle_next_option);
    league_set_hook(gLeague, 0x17, 1, &selectFindActiveBit);
    league_set_hook(gLeague, 0x17, 0x10, &resetSelectState);
    league_set_hook(gLeague, 0x17, 0x20, &select_state_reset);
    league_set_hook_entry(gLeague, 2, 0x20, &selectScreenReset);
    league_set_hook(gLeague, 0x18, 0x10, &selectStartRound);
    league_set_hook(gLeague, 0x19, 0x10, &initCarSelectScreen);
    league_set_hook(gLeague, 0x1A, 0x10, &initCarSelectScreen);
    league_set_hook(gLeague, 0x1B, 0x10, &select_exit_to_race);
    league_set_hook(gLeague, 0x1B, 0x10, &select_init_flags);
    league_set_hook(gLeague, 0x1C, 0x10, &select_reset_entries);
    league_set_hook(gLeague, 0x1D, 0x10, &selectResetToDefaults);
    league_set_hook_entry(gLeague, 3, 0x20, &select_exit_to_race);
    league_set_hook(gLeague, 0x1E, 4, &cycleSelectToggle);
    league_set_hook(gLeague, 0x1E, 8, &cycleSelectToggle);
    league_set_hook(gLeague, 0x1F, 4, &stream_slot_select_prev);
    league_set_hook(gLeague, 0x1F, 8, &selectStepStreamOption);
    league_set_hook(gLeague, 0x20, 4, &selectTickSlotTimer);
    league_set_hook(gLeague, 0x20, 8, &raiseSelectSlotValue);
    league_set_hook(gLeague, 0x21, 4, &selectStepStreamSteps);
    league_set_hook(gLeague, 0x21, 8, &stream_slot_advance);
    league_set_hook(gLeague, 0x22, 4, &selectStepStreamEntry);
    league_set_hook(gLeague, 0x22, 8, &selectAdvanceSlotCount);
    league_set_hook(gLeague, 0x23, 0x10, &select_pick_next_state);
    league_set_hook_entry(gLeague, 4, 0x20, &select_pick_next_state);
    league_set_hook(gLeague, 0x24, 0x10, &selectSetupCurrentCar);
    league_set_hook(gLeague, 0x25, 0x10, &selectSetupCurrentCar);
    league_set_hook(gLeague, 0x26, 0x10, &selectSetupCurrentCar);
    league_set_hook(gLeague, 0x27, 0x10, &selectSetupCurrentCar);
    league_set_hook(gLeague, 0x25, 2, &select_set_flag_return1);
    league_set_hook(gLeague, 0x25, 1, &select_set_flag_return1);
    league_set_hook(gLeague, 0x24, 2, &select_set_flag_return1);
    league_set_hook(gLeague, 0x24, 1, &select_set_flag_return1);
    league_set_hook(gLeague, 0x26, 1, &select_set_flag_return1);
    league_set_hook(gLeague, 0x26, 2, &select_set_flag_return1);
    league_set_hook(gLeague, 0x27, 1, &select_set_flag_return1);
    league_set_hook(gLeague, 0x27, 2, &select_set_flag_return1);
    league_set_hook(gLeague, 0x28, 1, &selectAdvanceCounter);
    league_set_hook(gLeague, 0x28, 2, &selectAdvanceSubItem);
    league_set_hook(gLeague, 0x28, 0x10, &advanceResultsSlot);
    league_set_hook(gLeague, 0x28, 0x20, &selectUpdateRecordTexture);
    league_set_hook_entry(gLeague, 5, 0x20, &selectCountdownTick);
    M2C_FIELD(gSelectState, s8 *, 0x22F) = 0;
    M2C_FIELD(gSelectState, M2C_UNK **, 0x288) = &selectUpdateMenuFromRecords;
    M2C_FIELD(gSelectState, M2C_UNK **, 0x28C) = &selectDrawCountLabel;
}
