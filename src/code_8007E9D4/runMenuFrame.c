#include "common.h"

typedef struct MItem { void (*draw)(s32, s32, s32); s32 action; u8 type; u8 pad9; u8 visible; u8 padB; } MItem;
typedef struct MPage { void (*draw)(void); s32 def; MItem *items; u8 count; u8 first; u8 sel; u8 back; s32 timeout; } MPage;
typedef struct Menu { s16 pad0; s16 cur; u16 timer; s16 pad6; s32 (*get)(void); void (*cb)(s32); MPage *pages; } Menu;

extern s16 eventTableDispatch(MPage *, s32, s32, u8, s16 *, u8 *, Menu *, s32);
extern u8 resultsScreenActive;

/* Runs one frame of a menu: reads input, draws the visible items and the page
 * overlay (unless resultsScreenActive is set), then sends the input to the item and the back
 * action. The selection and current page change when the handler asks for it. */
/* Runs one frame of a menu: reads input, draws the visible items and the page overlay (unless resultsScreenActive is set), then sends the input to the item and the back action. The selection and current page change when the handler asks for it. */ void runMenuFrame(Menu *menu) {
    MPage *curPage;
    s32 inputBits;
    u8 wasPressed;
    u8 itemIdx;
    MItem *curItem;
    s16 dispatchResult;
    s16 newCur;
    u8 handled;

    curPage = &menu->pages[menu->cur];
    inputBits = menu->get();
    wasPressed = 0;
    if (menu->cb != NULL) {
        menu->cb(inputBits);
    }
    if (menu->timer == curPage->timeout) {
        if (menu->timer != 0) {
            inputBits = 0x10000;
            menu->timer = 0;
        }
    } else if (inputBits != 0) {
        wasPressed = 1;
    }
    if (resultsScreenActive == 0) {
        for (itemIdx = 0; itemIdx < curPage->count; itemIdx++) {
            if (curPage->items[itemIdx].draw != NULL && curPage->items[itemIdx].visible != 0) {
                curPage->items[itemIdx].draw(itemIdx + curPage->first == curPage->sel, itemIdx + curPage->first, itemIdx);
            }
        }
        if (curPage->draw != NULL) {
            curPage->draw();
        }
    }
    handled = 0;
    newCur = dispatchResult = -1;
    if (curPage->count != 0) {
        dispatchResult = eventTableDispatch(curPage, curPage->items[curPage->sel - curPage->first].action, inputBits, curPage->items[curPage->sel - curPage->first].type, &newCur, &handled, menu, curPage->sel);
        if (dispatchResult != -1) {
            curPage->sel = dispatchResult;
        }
        if (newCur != -1) {
            menu->cur = newCur;
        }
    }
    if (handled == 0 && curPage->back != 0) {
        dispatchResult = eventTableDispatch(curPage, curPage->def, inputBits, curPage->back, &newCur, &handled, menu, 0);
        if (dispatchResult != -1) {
            curPage->sel = dispatchResult;
        } else if (newCur != dispatchResult) {
            menu->cur = newCur;
            menu->pages[newCur].sel = menu->pages[newCur].first;
        }
    }
    if (wasPressed && handled) {
        menu->timer = 0;
    }
    menu->timer++;
}
