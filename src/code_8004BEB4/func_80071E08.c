#include "common.h"

s32 select_arm_if_clear(void);
s32 select_shutdown_pending(void);
s32 asset_list_teardown(void);

/* Tears down the asset list and the two subsystems it depends on. */
/* Disarms the select input, runs the pending shutdown, and tears down the asset list. */ void selectTeardownSubsystems(void)
{
    select_arm_if_clear();
    select_shutdown_pending();
    asset_list_teardown();
}
