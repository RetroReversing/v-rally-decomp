#include "common.h"

#ifdef PORT
typedef struct { uintptr_t w0, w1; } Gfx;
#else
typedef struct { u32 w0, w1; } Gfx;
#endif
typedef struct { u8 pad[8]; s16 x0, y0, x1, y1; } Vp;
s32 view_get_ctx_id(void *);
Gfx *gfx_get_dl(s32);
void gfx_set_dl(s32, Gfx *);
void gfx_push_mtx(s32, s32);
void gfx_round_vtx_pos(s32);
void gfx_set_quad_pos(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
u16 gfx_append_quad(s32, s32);
void gfx_set_quad_colors_shared_alpha(s32, s32, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
s32 mtx_pool_alloc();
void guMtxF2L(f32 *, s32);
void guMtxIdent(void *);
void guOrthoF(f32 *, f32, f32, f32, f32, f32, f32, f32);
extern char sOverlayDl[];
extern u8 gOrderState[];
/* Fill colour components of the quad at 0x741B (the last one is volatile). */
#define QUAD_RGB (*(volatile u8 *)(gOrderState + 0x741B))

/* Draws a full-screen quad over the viewport vp. Sets an identity matrix, pushes an ortho
 * projection sized to vp, runs the overlay display list sOverlayDl, then emits the quad and
 * restores the matrix stack. */
void drawFullScreenQuad(Vp *vp) {
    f32 orthoMf[4][4];
    void *identMtx;
    s32 ctx;
    s32 mtxIdx;
    u16 quadIdx;
    Gfx *dl;

    identMtx = gOrderState + 0x6E30;
    guMtxIdent(identMtx);
    ctx = view_get_ctx_id(vp);
    dl = gfx_get_dl(ctx);
#ifdef PORT
    { Gfx *_g = dl++; _g->w0 = 0xDA380003; _g->w1 = (uintptr_t)identMtx; }
#else
    { Gfx *_g = dl++; _g->w0 = 0xDA380003; _g->w1 = (u32)identMtx; }
#endif
    gfx_set_dl(ctx, dl);
    mtxIdx = mtx_pool_alloc();
    guOrthoF(orthoMf[0], 0.0f, vp->x1, vp->y1, 0.0f, -1.0f, 10.0f, 1.0f);
    guMtxF2L(orthoMf[0], mtxIdx);
    gfx_push_mtx(ctx, mtxIdx);
    gfx_round_vtx_pos(ctx);
    dl = gfx_get_dl(ctx);
#ifdef PORT
    { Gfx *_g = dl++; _g->w0 = 0xDE000000; _g->w1 = (uintptr_t)sOverlayDl; }
#else
    { Gfx *_g = dl++; _g->w0 = 0xDE000000; _g->w1 = (u32)sOverlayDl; }
#endif
    gfx_set_dl(ctx, dl);
    quadIdx = gfx_append_quad(ctx, 0);
    gfx_set_quad_pos(ctx, quadIdx, 0, 0, 0, vp->x1, vp->y0, 0, vp->x1, vp->y1, 0, vp->x0, vp->y1, 0);
    {
        gfx_set_quad_colors_shared_alpha(ctx, quadIdx, gOrderState[0x741B], gOrderState[0x741B], gOrderState[0x741B], QUAD_RGB, QUAD_RGB, QUAD_RGB, QUAD_RGB, QUAD_RGB, QUAD_RGB, QUAD_RGB, QUAD_RGB, QUAD_RGB, *(volatile u8 *)(gOrderState + 0x7419));
    }
    gfx_round_vtx_pos(ctx);
}
