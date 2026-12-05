#include "common.h"

typedef struct {char b[5];} Copy5;
typedef struct {char b[10];} Copy10;
extern void *gLeague,*gRecords;
extern s32 D_800C6880,gLeagueCountdown;
extern f32 gSpeedAccum;
extern u8 D_800B3DA8[];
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
void league_set_hook(void *,s32,s32,void (*)(void)); /* extern */
M2C_UNK setRecordSlotValue(void *, M2C_UNK, s32);        /* extern */
void league_set_hook_entry(void *,s32,s32,void (*)(void)); /* extern */
extern s32 gRecordTimeScale;
extern s32 gRaceFlags;
extern u8 gSelectResetPending;
extern u8 gSelectResetFlag;
extern u8 select_reset_requested;
extern void *gSelectState;
extern u8 D_800A14D4;
extern M2C_UNK sSelectDemoName;
extern M2C_UNK sSelectChargeName;
extern M2C_UNK sSelectMenuBinName;
extern M2C_UNK gOrderState;
extern M2C_UNK stream_state;
void hookNoopEmptyI(void);
void selectLeagueNoopHook(void);
void select_league_hud_setup(void);
void results_draw_record_panel_entry(void);
void select_league_reset(void);
void leagueTickCountdown(void);
void orderSetFlag11F9(void);
void selectChooseLeagueState(void);
void select_reset_text_state(void);
void selectResetState(void);
void refreshLeagueHud(void);
void enterSelectState(void);
void select_reset_session(void);
void select_arm_reset_state(void);
void select_reset_requests(void);
void selectInitDefault(void);
void selectResetDefaults(void);
void select_reset_with_flags(void);
void leagueStartStage(void);
void select_reset_request_cb(void);
void select_reset_screen(void);
void select_clear_reset_flag(void);
void slot_select_prev(void);
void selectStepSlotOrStartTimer(void);
void setupStreamFrame(void);
void selectSetCallbacks(void);
void voicesSetIdleFromSpeed(void);
void updateSpeedToVoices(void);
void rampSelectVolumeToOne(void);
void select_clamp_speed_cb(void);
void stream_ramp_step(void);
void select_clamp_speed_alt_cb(void);
void toggleSelectFlagAndNotify(void);
void selectToggleFlag0001(void);
void slot_cycle_selection(void);
void decrementSlotSelection(void);
void selectAdvanceStep(void);
void selectStepBack(void);
void select_toggle_slots(void);
void select_reset_defaults(void);
void clearSelectionState(void);
void resetSelectSession(void);
void selectResetAndSetCallbacks(void);
void select_label_state_enter(void);
void select_hook_callbacks(void);
void streamToggleSelection(void);
void toggle_sel_flag(void);
void toggleSelectFlagState(void);
void toggleStreamFlag200(void);
void toggleSelectedObjFlag(void);
void advanceSelectStep(void);
void slotConsumeSelectFlag(void);
void slotClaimFlagBit(void);
void stream_update_car_mask(void);
void toggleSlot1DSelected(void);
void toggleRecordSelected(void);
void toggle_slot_sel_bit4(void);
void selectToggleFlag0800(void);
void toggleFlagReportSlot(void);

/* Sets up the league select screen: configures the timers and button hooks on gLeague, then either handles a pending reset or starts the select state machine. */ /* Sets up the league select screen: configures the timers and button hooks on gLeague, then either handles a pending reset or starts the select state machine. */ void select_league_setup(void) {
    s32 unused_a2;
    s32 unused_a2_2;
    void *league_sub;
    void *unused_state;
    void *track_buf;

    *(s32*)0x800B6880 = 5;
    gLeagueCountdown = (s32) (gRecordTimeScale * 3);
    setRecordSlotValue(gLeague, 0, gRecordTimeScale * 8);
    league_set_hook_entry(gLeague, 0, 0x10, &orderSetFlag11F9);
    league_set_hook_entry(gLeague, 0, 0x10000, &selectChooseLeagueState);
    setRecordSlotValue(gLeague, 3, gRecordTimeScale * 0x3C);
    league_set_hook(gLeague, 0, 0x10, &leagueStartStage);
    league_set_hook(gLeague, 1, 0x10, &leagueStartStage);
    league_set_hook(gLeague, 2, 0x10, &leagueStartStage);
    league_set_hook_entry(gLeague, 3, 0x10000, &leagueStartStage);
    setRecordSlotValue(gLeague, 1, gRecordTimeScale * 0x2D);
    league_set_hook_entry(gLeague, 1, 0x10000, &select_reset_request_cb);
    if (!(M2C_FIELD(gRecords, u16 *, 0x2C) & 0x20)) {
        setRecordSlotValue(gLeague,4,gRecordTimeScale*30);
    } else {
        setRecordSlotValue(gLeague,4,gRecordTimeScale*2);
    }
    league_set_hook_entry(gLeague, 4, 0x10000, &select_reset_screen);
    league_set_hook_entry(gLeague, 4, 0x10, &select_reset_screen);
    setRecordSlotValue(gLeague, 5, 1);
    league_set_hook_entry(gLeague, 5, 0x10000, &select_clear_reset_flag);
    setRecordSlotValue(gLeague, 6, 3);
    league_set_hook_entry(gLeague, 6, 0x10000, &enterSelectState);
    league_set_hook_entry(gLeague, 6, 0x10, &enterSelectState);
    setRecordSlotValue(gLeague, 7, 3);
    league_set_hook_entry(gLeague, 7, 0x10000, &select_reset_session);
    setRecordSlotValue(gLeague, 2, gRecordTimeScale * 0x1E);
    league_set_hook_entry(gLeague, 2, 0x10000, &select_reset_text_state);
    league_set_hook_entry(gLeague, 2, 0x10, &select_reset_text_state);
    if (!(M2C_FIELD(gRecords, u16 *, 0x2C) & 0x20)) {
        setRecordSlotValue(gLeague,8,gRecordTimeScale*60);
    } else {
        setRecordSlotValue(gLeague,8,gRecordTimeScale*2);
    }
    league_set_hook_entry(gLeague, 8, 0x10000, &select_arm_reset_state);
    league_set_hook(gLeague, 4, 0x10, &selectInitDefault);
    league_set_hook(gLeague, 6, 0x10, &selectResetDefaults);
    league_set_hook(gLeague, 5, 0x10, &select_reset_with_flags);
    league_set_hook(gLeague, 8, 0x10, &selectSetCallbacks);
    league_set_hook(gLeague, 9, 0x10, &select_hook_callbacks);
    league_set_hook(gLeague, 7, 4, &slot_select_prev);
    league_set_hook(gLeague, 7, 8, &selectStepSlotOrStartTimer);
    league_set_hook(gLeague, 0xA, 8, &slot_cycle_selection);
    league_set_hook(gLeague, 0xA, 4, &decrementSlotSelection);
    league_set_hook(gLeague, 0x10, 8, &selectToggleFlag0001);
    league_set_hook(gLeague, 0x10, 4, &selectToggleFlag0001);
    league_set_hook(gLeague, 0xB, 8, &toggleSelectFlagAndNotify);
    league_set_hook(gLeague, 0xB, 4, &toggleSelectFlagAndNotify);
    league_set_hook(gLeague, 0xC, 8, &voicesSetIdleFromSpeed);
    league_set_hook(gLeague, 0xC, 4, &updateSpeedToVoices);
    league_set_hook(gLeague, 0xD, 8, &rampSelectVolumeToOne);
    league_set_hook(gLeague, 0xD, 4, &select_clamp_speed_cb);
    league_set_hook(gLeague, 0xE, 8, &stream_ramp_step);
    league_set_hook(gLeague, 0xE, 4, &select_clamp_speed_alt_cb);
    league_set_hook(gLeague, 0xF, 4, &selectStepBack);
    league_set_hook(gLeague, 0xF, 8, &selectAdvanceStep);
    league_set_hook(gLeague, 0x11, 4, &select_toggle_slots);
    league_set_hook(gLeague, 0x11, 8, &select_toggle_slots);
    league_set_hook(gLeague, 0x12, 0x10, &select_label_state_enter);
    league_set_hook(gLeague, 0x13, 0x10, &select_reset_defaults);
    league_set_hook(gLeague, 0x15, 0x10, &clearSelectionState);
    league_set_hook(gLeague, 0x15, 0x20, &clearSelectionState);
    league_set_hook(gLeague, 0x16, 0x10, &resetSelectSession);
    league_set_hook(gLeague, 0x16, 0x20, &clearSelectionState);
    league_set_hook(gLeague, 0x14, 0x10, &setupStreamFrame);
    league_set_hook_entry(gLeague, 9, 0x20, &setupStreamFrame);
    league_set_hook_entry(gLeague, 0xB, 0x20, &selectResetAndSetCallbacks);
    league_set_hook(gLeague, 0x18, 8, &streamToggleSelection);
    league_set_hook(gLeague, 0x18, 4, &streamToggleSelection);
    league_set_hook(gLeague, 0x19, 8, &toggleSelectFlagState);
    league_set_hook(gLeague, 0x19, 4, &toggleSelectFlagState);
    league_set_hook(gLeague, 0x17, 8, &toggleStreamFlag200);
    league_set_hook(gLeague, 0x17, 4, &toggleStreamFlag200);
    league_set_hook(gLeague, 0x1A, 8, &toggleSelectedObjFlag);
    league_set_hook(gLeague, 0x1A, 4, &toggleSelectedObjFlag);
    league_set_hook(gLeague, 0x1B, 8, &advanceSelectStep);
    league_set_hook(gLeague, 0x1B, 4, &slotConsumeSelectFlag);
    league_set_hook(gLeague, 0x1C, 8, &slotClaimFlagBit);
    league_set_hook(gLeague, 0x1C, 4, &stream_update_car_mask);
    league_set_hook(gLeague, 0x1D, 8, &toggleSlot1DSelected);
    league_set_hook(gLeague, 0x1D, 4, &toggleSlot1DSelected);
    league_set_hook(gLeague, 0x1E, 8, &toggle_sel_flag);
    league_set_hook(gLeague, 0x1E, 4, &toggle_sel_flag);
    league_set_hook(gLeague, 0x1F, 8, &toggleRecordSelected);
    league_set_hook(gLeague, 0x1F, 4, &toggleRecordSelected);
    league_set_hook(gLeague, 0x20, 8, &toggle_slot_sel_bit4);
    league_set_hook(gLeague, 0x20, 4, &toggle_slot_sel_bit4);
    league_set_hook(gLeague, 0x21, 8, &selectToggleFlag0800);
    league_set_hook(gLeague, 0x21, 4, &selectToggleFlag0800);
    league_set_hook(gLeague, 0x22, 8, &toggleFlagReportSlot);
    league_set_hook(gLeague, 0x22, 4, &toggleFlagReportSlot);
    league_set_hook(gLeague, 0x23, 0x10, &setupStreamFrame);
    league_set_hook_entry(gLeague, 0xA, 0x20, &setupStreamFrame);
    setRecordSlotValue(gLeague, 0xC, 3);
    league_set_hook_entry(gLeague, 0xC, 0x10000, &select_reset_requests);
    if (gSelectResetPending != 0) {
        gSelectResetPending = 0;
        M2C_FIELD(gLeague, s16 *, 2) = 5;
        return;
    }
    if (gSelectResetFlag != 0) {
void *sel_state_ptr;
void *league_obj;

        league_obj=gLeague;
        sel_state_ptr=gSelectState;
        M2C_FIELD(league_obj, s16 *, 2) = 7;
        *(Copy5*)((u8*)sel_state_ptr+0x2a1)=*(Copy5*)&sSelectDemoName;
        gSelectResetPending = 0;
        M2C_FIELD(gSelectState, M2C_UNK **, 0x288) = &hookNoopEmptyI;
        M2C_FIELD(gSelectState, M2C_UNK **, 0x28C) = &selectLeagueNoopHook;
        return;
    }
    if (select_reset_requested != 0) {
void *sel_state_ptr_2;
void *league_obj_2;

        league_obj_2=gLeague;
        sel_state_ptr_2=gSelectState;
        M2C_FIELD(league_obj_2, s16 *, 2) = 0xC;
        *(Copy10*)((u8*)sel_state_ptr_2+0x2a1)=*(Copy10*)&sSelectChargeName;
        select_reset_requested = 0;
        M2C_FIELD(gSelectState, M2C_UNK **, 0x288) = &select_league_hud_setup;
        M2C_FIELD(gSelectState, M2C_UNK **, 0x28C) = &results_draw_record_panel_entry;
        return;
    }
    if (M2C_FIELD(gRecords, u16 *, 0x1E) == 7) {
        if (D_800A14D4 != 0) {
            *(s32*)0x800B6880 = 5;
            M2C_FIELD(gSelectState, M2C_UNK **, 0x288) = &select_league_reset;
            M2C_FIELD(gSelectState, M2C_UNK **, 0x28C) = &leagueTickCountdown;
            return;
        }
        *(s32*)0x800B6880 = 5;
        M2C_FIELD(gSelectState, M2C_UNK **, 0x288) = &select_league_reset;
        M2C_FIELD(gSelectState, M2C_UNK **, 0x28C) = &leagueTickCountdown;
        return;
    }
    if (!(gRaceFlags & 0x40)) {
        gRaceFlags |= 0x40;
        voicesSetIdleParams(1);
        order_recv_msg();
        track_buf = D_800B3DA8;
        streamOpenPath(track_buf, &sSelectMenuBinName);
        start_track_voices(track_buf);
        voicesSetIdleValue((s32) (gSpeedAccum * 112.0f));
    }
    league_sub = M2C_FIELD(gLeague, void **, 0x10);
    M2C_FIELD(gLeague, s16 *, 2) = 8;
    M2C_FIELD(league_sub, u8 *, 0xAE) = (u8) M2C_FIELD(league_sub, u8 *, 0xAD);
    M2C_FIELD(gSelectState, M2C_UNK **, 0x288) = &selectResetState;
    M2C_FIELD(gSelectState, M2C_UNK **, 0x28C) = &refreshLeagueHud;
}
