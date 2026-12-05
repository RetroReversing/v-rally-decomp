#include "common.h"

s32 view_get_ctx_id();
s32 gfx_get_dl(s32);
void gfx_set_dl(s32, s32);
void viewGfxAppendSetupDl(s32 *);

/* Gets the current view's context id and its display-list pointer, lets viewGfxAppendSetupDl update the pointer, then stores it back. */
void view_gfx_setup(void) {
    s32 dl;
    s32 ctxId;

    ctxId = view_get_ctx_id();
    dl = gfx_get_dl(ctxId);
    viewGfxAppendSetupDl(&dl);
    gfx_set_dl(ctxId, dl);
}
