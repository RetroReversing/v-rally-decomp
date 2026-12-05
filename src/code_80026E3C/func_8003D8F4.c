#include "common.h"

typedef void (*SpriteHook)(void *);
void add_label_sprites(s32,s32,s32,SpriteHook,u8*,u16,u8*);
extern char stream_state[];
void timer_display_update(void *);

/* Places the timer labels for the HUD mode in hud->mode (offset 0xE): mode 1 sets the label
 * positions from the layout box (offset 0x178 of the context), mode 2 places them only while
 * the state at 0x1E is zero, then draws them at (x, y) with timer_display_update. */
/* Places the timer labels for the HUD mode in hudState (offset 0xE) and draws them with timer_display_update. */ void placeTimerLabels(s32 ownerObj, u8 *sprites) {
    char *hudCtx;
    char *layoutBox;
    char *hudState;
    s32 x;
    s32 xShifted;
    s32 y;
    s32 layoutDy;

    hudCtx = *((char **)(stream_state + 0x7CD6));
    layoutBox = *((char **)(hudCtx + 0x178));
    x = *((s16 *)(layoutBox + 8));
    xShifted = x + 0x14;
    y = (*((s16 *)(layoutBox + 0xA))) + 6;
    layoutDy = (*((s16 *)(layoutBox + 0xE))) - 8;
    hudState = *((char **)(stream_state + 0x32F2));
    switch (*((u16 *)(hudState + 0xE))) {
    case 1:
        if ((*((u16 *)(hudState + 0x1E))) == 0) {
            x += 0x4A;
            add_label_sprites((s32)(ownerObj), x, y, &timer_display_update, sprites, 0, 0);
            return;
        } else {
            x += 0x1C;
            y = y + layoutDy - 0xE;
        }
        add_label_sprites((s32)(ownerObj), x, y, &timer_display_update, sprites, 0, 0);
        break;
    case 2:
        if ((*((u16 *)(hudState + 0x1E))) != 0) {
            return;
        }
        if (*((u16 *)(hudState + 0x12)) & 1) {
            y = y + layoutDy;
        } else {
            if ((*((s32 *)(hudCtx + 0xC))) == 3) {
                xShifted = x + 4;
            }
            x = xShifted;
            y += layoutDy;
        }
        y -= 0x1A;
        add_label_sprites((s32)(ownerObj), x, y, &timer_display_update, sprites, 0, 0);
        break;
    }
}
