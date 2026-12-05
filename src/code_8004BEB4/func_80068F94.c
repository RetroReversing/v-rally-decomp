#include "common.h"

s32 select_copy_entry_label();                            /* extern */
extern void *gSelectState;
extern s32 menu_setup_record_view;
extern s32 hudDrawPositionIcons;
extern s32 releaseOrderSlotHandles;

/* Copies the current entry label, then fills the select state's three handler slots (+0x288, +0x28C,
 * +0x290) with the record-view and two other menu callbacks. Returns 0. */
s32 selectSetHandlers(void) {
    select_copy_entry_label();
    *(void **)((u8 *)gSelectState + 0x288) = &menu_setup_record_view;
    *(void **)((u8 *)gSelectState + 0x28C) = &hudDrawPositionIcons;
    *(void **)((u8 *)gSelectState + 0x290) = &releaseOrderSlotHandles;
    return 0;
}
