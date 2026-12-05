#include "common.h"

/* Wires up the track-select screen: one-time voice and order init, the league menu hook table, and the per-race-state screen callbacks. */ /* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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
M2C_UNK setRecordStatus(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK league_set_hook(void *, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK league_set_hook_entry(void *, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
extern s32 gRaceFlags;
extern void *gSelectState;
extern M2C_UNK D_800A56B0;
extern M2C_UNK gOrderState;
extern M2C_UNK stream_state;
extern M2C_UNK select_menu_setup;
extern M2C_UNK selectInitDefaultItem;
extern M2C_UNK selectEmptyHook;
extern M2C_UNK hud_draw_counter_text;
extern M2C_UNK select_install_league_callback;
extern M2C_UNK selectRestartWithHooks;
extern M2C_UNK league_season_setup;
extern M2C_UNK updateSelectedMenuEntry;
extern M2C_UNK streamStepCountdown;
extern M2C_UNK select_step_next;
extern M2C_UNK enterStageSelect;
extern M2C_UNK selectFinishItem;
extern M2C_UNK selectScreenSetup;
extern M2C_UNK init_stage_screen;
extern M2C_UNK restartStream;
extern M2C_UNK drawSelectEntryList;
extern M2C_UNK select_shutdown_pending_stub;
extern M2C_UNK select_arm_first_entry;
extern M2C_UNK select_reset_flags;
extern M2C_UNK select_start_race;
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

extern void *gLeague;
extern void *gRecords;
extern s32 gRaceState;
/* Wires up the track-select screen: one-time voice and order init, the league menu hook table, and the per-race-state screen callbacks. */ void select_setup_league_hooks(void) {
    M2C_UNK hook_a2;
    M2C_UNK hook_a3;
    u16 rec_mode;
    void *league_entry_c;
    void *order_stream;
    void *league_entry;
    void *league_entry_b;
    void *league_ref;
    void *league_ref_b;
    void *sel_state;
    void *records;

    if (!(gRaceFlags & 0x40)) {
        gRaceFlags |= 0x40;
        voicesSetIdleParams(1);
        order_recv_msg();
        order_stream = (u8 *)&gOrderState + 0x5558;
        streamOpenPath(order_stream, &D_800A56B0);
        start_track_voices(order_stream);
        voicesSetIdleValue((s32) (M2C_FIELD(&stream_state, f32 *, 0x3332) * 112.0f));
    }
    rec_mode = M2C_FIELD(gRecords, u16 *, 0x1E);
    if (((rec_mode >= 5U) | (rec_mode == 0)) != 0) {
        M2C_FIELD(gRecords, u16 *, 0x1E) = 1U;
    }
    M2C_FIELD(gSelectState, s8 *, 0x245) = 0;
    M2C_FIELD(gSelectState, s8 *, 0x228) = 0;
    league_set_hook(gLeague, 0, 0x10, &select_state_init_hooks);
    league_set_hook(gLeague, 1, 0x10, &selectInitDefaultItem);
    league_set_hook(gLeague, 2, 0x10, &select_install_league_callback);
    league_set_hook(gLeague, 3, 0x10, &select_menu_setup);
    league_set_hook_entry(gLeague, 0, 0x20, &select_menu_setup);
    setRecordStatus(gLeague, 8, 1, 1);
    league_set_hook(gLeague, 8, 2, &select_step_next);
    league_set_hook(gLeague, 8, 1, &streamStepCountdown);
    league_set_hook(gLeague, 8, 0x20, &selectFinishItem);
    league_set_hook_entry(gLeague, 1, 0x20, &selectRestartWithHooks);
    if (M2C_FIELD(gRecords, u16 *, 0x2C) & 0x100) {
        setRecordStatus(gLeague, 0xD, 1, 1);
    } else {
        setRecordStatus(gLeague, 0xD, 0, 0);
    }
    league_set_hook(gLeague, 0xD, 2, &select_step_next);
    league_set_hook(gLeague, 0xD, 1, &streamStepCountdown);
    league_set_hook(gLeague, 0xD, 0x10, &enterStageSelect);
    league_set_hook(gLeague, 0xD, 0x20, &selectFinishItem);
    league_set_hook_entry(gLeague, 2, 0x20, &selectScreenSetup);
    league_set_hook(gLeague, 0xE, 0x10, &restartStream);
    league_set_hook(gLeague, 0xF, 0x10, &initCarSelectScreen);
    league_set_hook(gLeague, 0x10, 0x10, &initCarSelectScreen);
    league_set_hook(gLeague, 0x11, 0x10, &select_arm_first_entry);
    league_set_hook(gLeague, 0x12, 0x10, &select_reset_flags);
    league_set_hook(gLeague, 0x13, 0x10, &select_start_race);
    league_set_hook(gLeague, 0x14, 4, &cycleSelectToggle);
    league_set_hook(gLeague, 0x14, 8, &cycleSelectToggle);
    league_set_hook(gLeague, 0x15, 4, &stream_slot_select_prev);
    league_set_hook(gLeague, 0x15, 8, &selectStepStreamOption);
    league_set_hook(gLeague, 0x16, 4, &selectTickSlotTimer);
    league_set_hook(gLeague, 0x16, 8, &raiseSelectSlotValue);
    league_set_hook(gLeague, 0x17, 4, &selectStepStreamSteps);
    league_set_hook(gLeague, 0x17, 8, &stream_slot_advance);
    league_set_hook(gLeague, 0x18, 4, &selectStepStreamEntry);
    league_set_hook(gLeague, 0x18, 8, &selectAdvanceSlotCount);
    league_set_hook(gLeague, 0x19, 0x10, &select_pick_next_state);
    league_set_hook_entry(gLeague, 4, 0x20, &select_pick_next_state);
    league_set_hook(gLeague, 0x1A, 0x10, &selectSetupCurrentCar);
    league_set_hook(gLeague, 0x1B, 0x10, &selectSetupCurrentCar);
    league_set_hook(gLeague, 0x1C, 0x10, &selectSetupCurrentCar);
    league_set_hook(gLeague, 0x1D, 0x10, &selectSetupCurrentCar);
    league_set_hook(gLeague, 0x1B, 2, &select_set_flag_return1);
    league_set_hook(gLeague, 0x1B, 1, &select_set_flag_return1);
    league_set_hook(gLeague, 0x1A, 2, &select_set_flag_return1);
    league_set_hook(gLeague, 0x1A, 1, &select_set_flag_return1);
    league_set_hook(gLeague, 0x1C, 1, &select_set_flag_return1);
    league_set_hook(gLeague, 0x1C, 2, &select_set_flag_return1);
    league_set_hook(gLeague, 0x1D, 1, &select_set_flag_return1);
    league_set_hook(gLeague, 0x1D, 2, &select_set_flag_return1);
    league_set_hook(gLeague, 0x1E, 1, &selectAdvanceCounter);
    league_set_hook(gLeague, 0x1E, 2, &selectAdvanceSubItem);
    league_set_hook(gLeague, 0x1E, 0x10, &advanceResultsSlot);
    league_set_hook(gLeague, 0x1E, 0x20, &selectUpdateRecordTexture);
    league_set_hook_entry(gLeague, 5, 0x20, &selectCountdownTick);
    M2C_FIELD(gSelectState, s8 *, 0x22F) = 0;
    if (M2C_FIELD(&stream_state, u8 *, 0x5D56) == 4) {
        league_entry = M2C_FIELD(gLeague, void **, 0x10);
        M2C_FIELD(gLeague, s16 *, 2) = 0;
        M2C_FIELD(league_entry, u8 *, 0xE) = (u8) M2C_FIELD(league_entry, u8 *, 0xD);
        M2C_FIELD(gSelectState, M2C_UNK **, 0x288) = &selectEmptyHook;
        M2C_FIELD(gSelectState, M2C_UNK **, 0x28C) = &hud_draw_counter_text;
        return;
    }
    if (((gRaceState == 5) | (gRaceState == 2)) != 0) {
        M2C_FIELD(gSelectState, M2C_UNK **, 0x288) = &selectEmptyHook;
        M2C_FIELD(gSelectState, M2C_UNK **, 0x28C) = &hud_draw_counter_text;
        return;
    }
    if (gRaceState == 0) {
        sel_state = gSelectState;
        league_ref_b = gLeague;
        M2C_FIELD(sel_state, M2C_UNK **, 0x288) = &init_stage_screen;
        M2C_FIELD(sel_state, M2C_UNK **, 0x28C) = &drawSelectEntryList;
        M2C_FIELD(sel_state, M2C_UNK **, 0x290) = &select_shutdown_pending_stub;
        league_entry_b = M2C_FIELD(league_ref_b, void **, 0x10);
        M2C_FIELD(league_ref_b, s16 *, 2) = 3;
        M2C_FIELD(league_entry_b, u8 *, 0x4A) = (u8) M2C_FIELD(league_entry_b, u8 *, 0x49);
        return;
    } else if (gRaceState == 3) {
        sel_state = gSelectState;
        league_ref = gLeague;
        M2C_FIELD(sel_state, M2C_UNK **, 0x288) = &league_season_setup;
        M2C_FIELD(sel_state, M2C_UNK **, 0x28C) = &updateSelectedMenuEntry;
        league_entry_c = M2C_FIELD(league_ref, void **, 0x10);
        records = gRecords;
        M2C_FIELD(league_ref, s16 *, 2) = 2;
        M2C_FIELD(league_entry_c, s8 *, 0x36) = (s8) (M2C_FIELD(league_entry_c, u8 *, 0x35) + M2C_FIELD(records, u8 *, 0x21));
        return;
    }
}
