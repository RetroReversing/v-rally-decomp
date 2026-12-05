#include "common.h"

extern void *gSelectState;
s32 select_copy_entry_label();
extern char rebuildCarEntryLists[];
extern char selectRefreshEntryState[];
extern char resetSelectView[];

/* Resets the select state: runs select_copy_entry_label, installs the three callbacks at
 * +0x288..+0x290 and clears the byte at +0x228. */
s32 select_state_init_hooks(void) {
    select_copy_entry_label();
    *(void **)((char *)gSelectState + 0x288) = rebuildCarEntryLists;
    *(void **)((char *)gSelectState + 0x28C) = selectRefreshEntryState;
    *(void **)((char *)gSelectState + 0x290) = resetSelectView;
    *(s8 *)((char *)gSelectState + 0x228) = 0;
    return 0;
}
