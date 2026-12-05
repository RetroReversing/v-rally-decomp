#include "common.h"

extern u16 gOrderEntryCount; extern s32 gRaceState;
typedef struct Menu {u16 pad,state; u8 pad4[12]; u8 *entries;} Menu;
typedef struct State {u8 pad[0x228]; u8 a228; u8 pad229[6]; u8 a22f; u8 pad230[0x15]; u8 a245; u8 pad246[0x42]; void *fn288,*fn28c,*fn290;} State;
extern void *gRecords; extern Menu *gLeague;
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
M2C_UNK order_recv_msg();
M2C_UNK streamOpenPath(void *, M2C_UNK *);
M2C_UNK start_track_voices(void *);
M2C_UNK voicesSetIdleParams(M2C_UNK);
M2C_UNK voicesSetIdleValue(s32);
M2C_UNK recordSetByte9(void *, M2C_UNK, M2C_UNK);
M2C_UNK setRecordStatus(void *, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK league_set_hook(void *, s32, M2C_UNK, M2C_UNK *);
M2C_UNK league_set_hook_entry(void *, M2C_UNK, M2C_UNK, M2C_UNK *);
extern s32 gRaceFlags;
extern State *gSelectState;
extern s8 gStreamPhase;
extern M2C_UNK D_800A5CD0;
extern M2C_UNK gOrderState;
extern M2C_UNK stream_state;
extern M2C_UNK select_menu_setup;
extern M2C_UNK selectInitDefaultItem;
extern M2C_UNK cycleSelectToggle;
extern M2C_UNK selectStepStreamOption;
extern M2C_UNK stream_slot_select_prev;
extern M2C_UNK selectTickSlotTimer;
extern M2C_UNK raiseSelectSlotValue;
extern M2C_UNK stream_slot_advance;
extern M2C_UNK selectStepStreamSteps;
extern M2C_UNK selectAdvanceSlotCount;
extern M2C_UNK selectStepStreamEntry;
extern M2C_UNK initCarSelectScreen;
extern M2C_UNK setLeagueResultSlots;
extern M2C_UNK selectDrawPercentLabel;
extern M2C_UNK toggleSlotSelectMode;
extern M2C_UNK func_8007081C;
extern M2C_UNK InitSelectHandlers;
extern M2C_UNK select_setup_callbacks;
extern M2C_UNK selectScreenUpdate;
extern M2C_UNK select_refresh_entry;
extern M2C_UNK select_enter_refresh_state;
extern M2C_UNK select_install_refresh_callback;
extern M2C_UNK resetSelectScreenHooks;
extern M2C_UNK finish_race_results;
extern M2C_UNK select_init_first_entry;
extern M2C_UNK selectResetAndGetBaseId;
extern M2C_UNK select_state_reset_b;
extern M2C_UNK race_save_and_reset;
extern M2C_UNK best_times_select_update;
extern M2C_UNK selectStepCounter;
extern M2C_UNK selectAdvanceStreamCursor;
extern M2C_UNK selectClearStateGetSlot;
extern M2C_UNK enterStreamSelectState;
extern M2C_UNK updateStageRecordSelection;
extern M2C_UNK selectTeardownSubsystems;
extern M2C_UNK select_mark_refresh;
extern M2C_UNK selectResetEntriesAlt;
extern M2C_UNK select_screen_enter;
extern M2C_UNK select_save_and_enter;
extern M2C_UNK select_setup_handlers;
extern M2C_UNK streamResetSelectScreen;
extern M2C_UNK advanceSelectMenuState;
extern M2C_UNK select_init_handlers;
extern M2C_UNK drawSelectListNodes;
extern M2C_UNK selectEnterPhase3;
extern M2C_UNK updateRaceStandings;
extern M2C_UNK drawRecordHudRows;
extern M2C_UNK select_set_flag_return1;
extern M2C_UNK selectCountdownTick;
extern M2C_UNK selectSetupCurrentCar;
extern M2C_UNK selectAdvanceCounter;
extern M2C_UNK selectAdvanceSubItem;
extern M2C_UNK advanceResultsSlot;
extern M2C_UNK selectUpdateRecordTexture;

/* Sets up the select screen: starts the track voices once, registers the league menu hooks, then picks the next select state from the race state. */
void select_screen_setup_hooks(void) {
    s32 pad[2];
    M2C_UNK spare_a2;
    M2C_UNK spare_a3;
    u32 hook_idx;
    void *stream_ctx;
    void *entries_4;
    void *entries_3;
    void *entries_0;
    void *entries_2;

    if (!(gRaceFlags & 0x40)) {
        gRaceFlags |= 0x40;
        voicesSetIdleParams(1);
        order_recv_msg();
        stream_ctx = (char *)&gOrderState + 0x5558;
        streamOpenPath(stream_ctx, &D_800A5CD0);
        start_track_voices(stream_ctx);
        voicesSetIdleValue((s32) (M2C_FIELD(&stream_state, f32 *, 0x3332) * 112.0f));
    }
    { void *settings = gRecords; State *st=gSelectState;
    M2C_FIELD(settings,s16*,0x1e)=5;
    st->a245=0; }
    gSelectState->a228 = 0;
    league_set_hook(gLeague, 0, 0x10, &select_install_refresh_callback);
    league_set_hook(gLeague, 1, 0x10, &select_enter_refresh_state);
    league_set_hook(gLeague, 2, 8, &toggleSlotSelectMode);
    league_set_hook(gLeague, 2, 4, &toggleSlotSelectMode);
    league_set_hook(gLeague, 3, 0x10, &select_setup_callbacks);
    league_set_hook(gLeague, 4, 0x10, &select_menu_setup);
    league_set_hook_entry(gLeague, 0, 0x20, &select_menu_setup);
    recordSetByte9(gLeague, 2, 0);
    league_set_hook(gLeague, 5, 0x10, &selectScreenUpdate);
    league_set_hook(gLeague, 7, 8, &func_8007081C);
    league_set_hook(gLeague, 7, 4, &func_8007081C);
    league_set_hook(gLeague, 6, 0x10, &selectInitDefaultItem);
    league_set_hook(gLeague, 8, 0x10, &InitSelectHandlers);
    league_set_hook_entry(gLeague, 1, 0x20, &InitSelectHandlers);
    league_set_hook_entry(gLeague, 2, 0x20, &resetSelectScreenHooks);
    if (M2C_FIELD(gRecords,u16 *,0x2c)&0x200) setRecordStatus(gLeague,0x21,1,1); else setRecordStatus(gLeague,0x21,0,0);
    hook_idx=0;
    league_set_hook(gLeague, 0x21, 2, &selectAdvanceStreamCursor);
    league_set_hook(gLeague, 0x21, 1, &selectStepCounter);
    league_set_hook(gLeague, 0x21, 0x10, &select_setup_handlers);
    league_set_hook(gLeague, 0x21, 0x20, &selectClearStateGetSlot);
    if (gOrderEntryCount != 0) {
        do {
            league_set_hook(gLeague, (hook_idx + 0x15) & 0xFFFF, 0x10, &enterStreamSelectState);
            hook_idx += 1;
        } while (hook_idx < (u16) gOrderEntryCount);
    }
    league_set_hook(gLeague, 0x22, 0x10, &selectResetAndGetBaseId);
    league_set_hook(gLeague, 0x23, 0x10, &select_state_reset_b);
    league_set_hook(gLeague, 0x24, 0x10, &race_save_and_reset);
    league_set_hook_entry(gLeague, 3, 0x20, &select_init_first_entry);
    league_set_hook(gLeague, 0x25, 0x10, &streamResetSelectScreen);
    league_set_hook(gLeague, 0x26, 0x10, &initCarSelectScreen);
    league_set_hook(gLeague, 0x27, 0x10, &initCarSelectScreen);
    league_set_hook(gLeague, 0x28, 0x10, &selectEnterPhase3);
    league_set_hook(gLeague, 0x29, 0x10, &select_mark_refresh);
    league_set_hook(gLeague, 0x2A, 0x10, &selectResetEntriesAlt);
    league_set_hook(gLeague, 0x2B, 0x10, &select_screen_enter);
    league_set_hook(gLeague, 0x2C, 0x10, &select_save_and_enter);
    league_set_hook(gLeague, 0x2D, 4, &cycleSelectToggle);
    league_set_hook(gLeague, 0x2D, 8, &cycleSelectToggle);
    league_set_hook(gLeague, 0x2E, 4, &stream_slot_select_prev);
    league_set_hook(gLeague, 0x2E, 8, &selectStepStreamOption);
    league_set_hook(gLeague, 0x2F, 4, &selectTickSlotTimer);
    league_set_hook(gLeague, 0x2F, 8, &raiseSelectSlotValue);
    league_set_hook(gLeague, 0x30, 4, &selectStepStreamSteps);
    league_set_hook(gLeague, 0x30, 8, &stream_slot_advance);
    league_set_hook(gLeague, 0x31, 4, &selectStepStreamEntry);
    league_set_hook(gLeague, 0x31, 8, &selectAdvanceSlotCount);
    league_set_hook(gLeague, 0x32, 0x10, &select_init_handlers);
    league_set_hook_entry(gLeague, 6, 0x20, &select_init_handlers);
    league_set_hook_entry(gLeague, 5, 0x10, &advanceSelectMenuState);
    league_set_hook(gLeague, 0x33, 0x10, &selectSetupCurrentCar);
    league_set_hook(gLeague, 0x34, 0x10, &selectSetupCurrentCar);
    league_set_hook(gLeague, 0x35, 0x10, &selectSetupCurrentCar);
    league_set_hook(gLeague, 0x36, 0x10, &selectSetupCurrentCar);
    league_set_hook(gLeague, 0x34, 2, &select_set_flag_return1);
    league_set_hook(gLeague, 0x34, 1, &select_set_flag_return1);
    league_set_hook(gLeague, 0x33, 2, &select_set_flag_return1);
    league_set_hook(gLeague, 0x33, 1, &select_set_flag_return1);
    league_set_hook(gLeague, 0x35, 1, &select_set_flag_return1);
    league_set_hook(gLeague, 0x35, 2, &select_set_flag_return1);
    league_set_hook(gLeague, 0x36, 1, &select_set_flag_return1);
    league_set_hook(gLeague, 0x36, 2, &select_set_flag_return1);
    league_set_hook(gLeague, 0x37, 1, &selectAdvanceCounter);
    league_set_hook(gLeague, 0x37, 2, &selectAdvanceSubItem);
    league_set_hook(gLeague, 0x37, 0x10, &advanceResultsSlot);
    league_set_hook(gLeague, 0x37, 0x20, &selectUpdateRecordTexture);
    league_set_hook_entry(gLeague, 7, 0x20, &selectCountdownTick);
    gSelectState->a22f = 0;
    if (M2C_FIELD(&stream_state, u8 *, 0x5D56) == 4) {
        entries_4 = gLeague->entries;
        gLeague->state = 1;
        M2C_FIELD(entries_4, u8 *, 0x22) = (u8) M2C_FIELD(entries_4, u8 *, 0x21);
        gSelectState->fn288 = &select_refresh_entry;
        return;
    }
    { s32 state=gRaceState;
    if(state==5) {
        { void *settings=gRecords; State *st=gSelectState;
        M2C_FIELD(settings,s16*,0x20)=0;
        st->fn288 = &setLeagueResultSlots;
        st->fn28c = &selectDrawPercentLabel; }
        return;
    } else if(state==3) {
        { void *settings=gRecords;
        u8 val=M2C_FIELD(&stream_state,u8*,0x7F50);
        State *st=gSelectState; Menu *menu=gLeague;
        M2C_FIELD(settings,s16*,0x20)=val;
        st->fn288 = &updateRaceStandings;
        st->fn28c = &drawRecordHudRows;
        entries_3 = menu->entries;
        menu->state = 5;
        M2C_FIELD(entries_3, u8 *, 0x72) = (u8) M2C_FIELD(entries_3, u8 *, 0x71);
        } return;
    } else if(state==0) {
        gSelectState->fn288 = &updateStageRecordSelection;
        gSelectState->fn290 = &selectTeardownSubsystems;
        gSelectState->fn28c = &drawSelectListNodes;
        entries_0 = gLeague->entries;
        gLeague->state = 4;
        M2C_FIELD(entries_0, u8 *, 0x5E) = (u8) M2C_FIELD(entries_0, u8 *, 0x5D);
        gStreamPhase = 0;
        return;
    } else if(state==2) {
        gSelectState->fn288 = &finish_race_results;
        gSelectState->fn28c = &best_times_select_update;
        entries_2 = gLeague->entries;
        gLeague->state = 3;
        M2C_FIELD(entries_2, u8 *, 0x4A) = (u8) M2C_FIELD(entries_2, u8 *, 0x49);
        return;
    } }
}
