#include "common.h"

typedef struct { s32 a; s32 b; s8 c; } S56;
extern void *gSelectState;
extern s8 gStreamPhase;
extern S56 D_800A56A0;
extern s32 select_set_entry_flag(s32, s32);
extern s32 select_menu_setup(s32, s32);
extern s32 asset_list_teardown(void);

/* Resets the select screen state: copies the default select block into the state, then tears down the assets. */
/* Resets the select screen: sets the entry flags to their defaults, copies the default select block into the state, then tears down the select assets. */ s32 selectResetToDefaults(void) {
    S56 *defaultBlock = &D_800A56A0;
    S56 *stateBlock;
    s8 c;
    *(s8 *)((u8 *)gSelectState + 0x2BD) = 1;
    select_set_entry_flag(0, 0);
    *(s8 *)((u8 *)gSelectState + 0x24D) = 0;
    stateBlock = (S56 *)((u8 *)gSelectState + 0x204);
    __builtin_memcpy(stateBlock, defaultBlock, 9);
    c = stateBlock->c;
    select_menu_setup(0, 0);
    gStreamPhase = 2;
    asset_list_teardown();
    return 0;
}
