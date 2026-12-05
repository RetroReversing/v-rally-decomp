#include "common.h"

s32 view_get_ctx_id(void *);
void *gfx_get_dl(s32);
void gfx_set_dl(s32, void *);
void gfx_push_mtx(s32, s32);
s32 mtx_pool_alloc(void);
void hud_draw_race_panel(void);
void menu_handle_input(void);
void guMtxF2L(void *, s32);
void guMtxIdent(void *);
void guOrthoF(void *, f32, f32, f32, f32, f32, f32, f32);
extern char stream_state[];
extern void *gCamera;

/* Builds the 2D orthographic projection for the current view and queues it on the
 * display list: identity matrix, orthographic matrix, then the two draw steps that follow. */
void drawOrthoOverlay(void) {
    s32 orthoMtx[16];
    void *identMtx;
    s32 projMtx;
    s32 viewCtx;
    s32 *dl;
    void *viewPtr;

    identMtx = stream_state + 0x80D2;
    guMtxIdent(identMtx);
    viewCtx = view_get_ctx_id(*(void **)((char *)gCamera + 0x178));
    dl = gfx_get_dl(viewCtx);
#ifdef PORT
    ((uintptr_t *)dl)[0] = 0xDA380003;
    ((uintptr_t *)dl)[1] = (uintptr_t)identMtx;
    gfx_set_dl(viewCtx, (void *)((uintptr_t *)dl + 2));
#else
    dl[0] = 0xDA380003;
    dl[1] = (s32)identMtx;
    gfx_set_dl(viewCtx, dl + 2);
#endif
    projMtx = mtx_pool_alloc();
    viewPtr = *(void **)((char *)gCamera + 0x178);
    guOrthoF(orthoMtx, (f32)*(s16 *)((char *)viewPtr + 8), (f32)*(s16 *)((char *)viewPtr + 0xC), (f32)*(s16 *)((char *)viewPtr + 0xE), (f32)*(s16 *)((char *)viewPtr + 0xA), -1.0f, 10.0f, 1.0f);
    guMtxF2L(orthoMtx, projMtx);
    gfx_push_mtx(view_get_ctx_id(*(void **)((char *)gCamera + 0x178)), projMtx);
    hud_draw_race_panel();
    menu_handle_input();
}
