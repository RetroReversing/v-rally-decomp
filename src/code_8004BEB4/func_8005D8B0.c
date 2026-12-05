#include "common.h"

extern u8 gLeagueFlag;
extern void *gLeague;
extern s32 gLeagueCountdown;

typedef struct VRLeagueEntry { u8 pad00[0x10]; s32 value; } VRLeagueEntry;
typedef struct VRLeague { u8 pad00[2]; s16 index; s16 timer; u8 pad06[10]; VRLeagueEntry *entries; } VRLeague;

/* Per-frame league tick: counts gLeagueCountdown down, and once it hits zero clears the league timer and
 * sets the countdown to -1. After that, the current league entry's value becomes 1 when gLeagueFlag is set,
 * otherwise 50 (0x32). */
void leagueTickCountdown(void) {
    if (gLeagueCountdown > 0) {
        gLeagueCountdown -= 1;
        return;
    }
    if (gLeagueCountdown == 0) {
        gLeagueCountdown = -1;
        ((VRLeague *) gLeague)->timer = 0;
    }
    if (gLeagueFlag == 1) {
        #ifdef PORT
        (((VRLeague *) gLeague)->entries + ((VRLeague *) gLeague)->index)->value = gLeagueFlag;
#else
        ((VRLeagueEntry *) ((s32) ((VRLeague *) gLeague)->entries + ((VRLeague *) gLeague)->index * 0x14))->value = (s32) gLeagueFlag;
#endif
        return;
    }
    #ifdef PORT
    (((VRLeague *) gLeague)->entries + ((VRLeague *) gLeague)->index)->value = 0x32;
#else
    ((VRLeagueEntry *) ((s32) ((VRLeague *) gLeague)->entries + ((VRLeague *) gLeague)->index * 0x14))->value = 0x32;
#endif
}
