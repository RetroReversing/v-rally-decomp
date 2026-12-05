#include "common.h"

void emitIdentityMtxForObjects(void);
void race_draw_player_list(void);

/* Emits the HUD object display lists, then draws the player views for the race. */
void race_draw_views(void) {
    emitIdentityMtxForObjects();
    race_draw_player_list();
}
