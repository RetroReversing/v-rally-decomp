#include "common.h"

#ifdef PORT
typedef struct { uintptr_t w0, w1; } Gfx;
#define ADDR(p) ((uintptr_t)(p))
#else
typedef struct { u32 w0, w1; } Gfx;
#define ADDR(p) ((u32)(p))
#endif
typedef struct { s32 x, y, z; } Vec3i;
typedef struct {
    char pad0[0x38];
    char mtx[0xD4];      /* 0x38 */
    f32 f10C, f110, f114; /* 0x10C */
    Vec3i eye;           /* 0x118 */
    Vec3i at;            /* 0x124 */
    f32 f130, f134, f138; /* 0x130 */
    char pad13C[0x3C];
    void *dl;            /* 0x178 */
} Camera;
typedef struct { char pad[0x14]; Gfx *gfx; } DLBuf;
typedef struct { char pad[0x104]; u16 persp; char pad106[0x52]; char light0[0x10]; char light1[0x10]; } View;
typedef struct { char pad[4]; s16 width; } FrameBuf;
typedef struct { char pad[0x44]; u16 a44[4]; u16 a4C[4]; u16 a54[4]; } Players;
typedef struct { char pad[0x237]; u8 track; } GameState;

#define GCMD(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }

void list_nth_node(s32, s32);
void *findObjectById(s32);
DLBuf *view_get_ctx_id(void *);
void view_set_rect(void *, s16 *);
Gfx *gfx_get_dl(DLBuf *);
void gfx_set_dl(DLBuf *, Gfx *);
void *obj_get_owner(FrameBuf *);
u32 osVirtualToPhysical(void *);
void camera_refresh_and_copy(void *, s16 *);
void *mtx_pool_alloc(void);
void guMtxF2L(void *, void *);
void guMtxIdent(void *);
void eulerRotationCopyRows(f32 *, void *);
void objBuildWorldMatrix(void *, void *, void *);
void gfx_push_mtx(DLBuf *, void *);
void draw_item_bar(void *, s32, f32, s32, s32);
void stream_load_slot_text(u8);
s32 pad_port_disconnected(u8);
void runEntryCommands(void *, s32);
void drawSpinningItemGroup(void *, s32, DLBuf *, void *);

extern s32 gStreamList;
extern Camera *gCamera;
extern Vec3i g_main_cam_eye;
extern Vec3i g_main_cam_at;
extern s16 D_800A16AC[4];
extern FrameBuf *gSceneSlot1;
extern u32 D_800B706C;
extern char gIdentityMtx[];
extern f32 D_800A1584[];
extern f32 D_800A158C;
extern char D_800A159C[];
extern f32 D_800A15D0;
extern s32 D_800C5E50;
extern GameState *gSelectState;
extern s32 D_800AFB40;
extern s32 D_800B5AF4;
extern s32 D_800AFA68;
extern Players *gControllerInputContext;
extern char D_800ADFB0[];
extern char D_800ADFEC[];

/* Per-frame draw for the track-select screen: points the two cameras at the preview, writes the RDP and RSP display-list commands for the viewport, and updates the track-change fade and controller-input masks. */ /* Per-frame draw for the track-select screen: points the two cameras at the preview, writes the RDP and RSP display-list commands for the viewport, and updates the track-change fade and controller-input masks. */ void select_screen_draw(void)
{
    DLBuf *ctx_buf;
    Gfx *gfx;
    View *view;
    void *mtx;
    void *tmp_mtx;
    u32 z_addr;
    s32 i;

    list_nth_node(gStreamList, 0);
    gCamera = findObjectById(3);
    ctx_buf = view_get_ctx_id(gCamera->dl);

    gCamera = findObjectById(3);
    gCamera->eye = g_main_cam_eye;
    gCamera->at = g_main_cam_at;
    gCamera->f130 = 0.0f;
    gCamera->f134 = 100.0f;
    gCamera->f138 = 0.0f;
    gCamera->f10C = 0.4f;
    gCamera->f110 = 0.4f;
    gCamera->f114 = 1.0f;
    view_set_rect(gCamera->dl, D_800A16AC);

    gCamera = findObjectById(1);
    gCamera->eye = g_main_cam_eye;
    gCamera->at = g_main_cam_at;
    gCamera->f130 = 0.0f;
    gCamera->f134 = 100.0f;
    gCamera->f138 = 0.0f;
    gCamera->f10C = 0.4f;
    gCamera->f110 = 0.4f;
    gCamera->f114 = 1.0f;

    gfx = gfx_get_dl(ctx_buf);
    GCMD(gfx++, 0xE7000000, 0);
    GCMD(gfx++, 0xE3000A01, 0x300000);
    z_addr = D_800B706C - 0x80000000;
    GCMD(gfx++, 0xFE000000, z_addr);
    GCMD(gfx++, 0xFF100000 | ((gSceneSlot1->width - 1) & 0xFFF), z_addr);
    GCMD(gfx++, 0xF7000000, 0xFFFCFFFC);
    GCMD(gfx++, 0xF6000000 | (((gSceneSlot1->width - 1) & 0x3FF) << 14) | (((D_800A16AC[3] - 1) & 0x3FF) << 2),
         ((D_800A16AC[0] & 0x3FF) << 14) | ((D_800A16AC[1] & 0x3FF) << 2));
    GCMD(gfx++, 0xE7000000, 0);
    GCMD(gfx++, 0xFF100000 | ((gSceneSlot1->width - 1) & 0xFFF), osVirtualToPhysical(obj_get_owner(gSceneSlot1)));
    GCMD(gfx++, 0xF7000000, 0x10001);
    GCMD(gfx++, 0xF6000000 | (((gSceneSlot1->width - 1) & 0x3FF) << 14) | (((D_800A16AC[3] - 1) & 0x3FF) << 2),
         ((D_800A16AC[0] & 0x3FF) << 14) | (((D_800A16AC[1] + 60) & 0x3FF) << 2));
    GCMD(gfx++, 0xE3000A01, 0);
    gfx_set_dl(ctx_buf, gfx);

    view = findObjectById(3);
    camera_refresh_and_copy(findObjectById(3), D_800A16AC);
    ctx_buf = view_get_ctx_id(((Camera *)view)->dl);
    gfx = gfx_get_dl(ctx_buf);
    tmp_mtx = mtx_pool_alloc();
    guMtxF2L(((Camera *)view)->mtx, tmp_mtx);
    guMtxIdent(gIdentityMtx);
    GCMD(gfx++, 0xDB0E0000, view->persp);
    GCMD(gfx++, 0xDA380003, ADDR(gIdentityMtx));
    GCMD(gfx++, 0xDC08000A, ADDR(view->light0));
    GCMD(gfx++, 0xDC08030A, ADDR(view->light1));
    GCMD(gfx++, 0xE7000000, 0);
    gfx_set_dl(ctx_buf, gfx);

    gCamera = findObjectById(3);
    ctx_buf = view_get_ctx_id(gCamera->dl);
    gCamera = findObjectById(1);
    mtx = gCamera->mtx;
    gCamera = findObjectById(3);
    tmp_mtx = mtx_pool_alloc();
    D_800A1584[0] = -90.0f;
    D_800A158C += 4.0f;
    eulerRotationCopyRows(D_800A1584, D_800A159C);
    D_800A15D0 = 80.0f;
    objBuildWorldMatrix(tmp_mtx, gCamera->mtx, D_800A159C);
    gfx_push_mtx(ctx_buf, tmp_mtx);
    GCMD(ctx_buf->gfx++, 0xFB000000, -1);
    draw_item_bar(gCamera->dl, 0, 4.0f, 0, 0xFF);

    if (D_800C5E50 == -1) {
        stream_load_slot_text(gSelectState->track);
        D_800C5E50 = gSelectState->track;
        D_800B5AF4 = gSelectState->track;
        D_800AFB40 = 0;
        for (i = 0; i < 4; i++) {
            if (pad_port_disconnected(i) != 0) {
                gControllerInputContext->a4C[i] &= 0x7FFF;
                gControllerInputContext->a44[i] &= 0x7FFF;
                gControllerInputContext->a54[i] &= 0x7FFF;
            }
        }
    } else if (D_800C5E50 != gSelectState->track) {
        if (D_800B5AF4 != gSelectState->track) {
            D_800B5AF4 = gSelectState->track;
            D_800AFB40 = 0;
        }
        D_800AFB40++;
        if (D_800AFB40 >= 13) {
            runEntryCommands(D_800ADFB0, 0);
            stream_load_slot_text(gSelectState->track);
            D_800C5E50 = gSelectState->track;
            D_800AFB40 = 0;
        }
        for (i = 0; i < 4; i++) {
            if (pad_port_disconnected(i) != 0) {
                gControllerInputContext->a4C[i] &= 0x7FFF;
                gControllerInputContext->a44[i] &= 0x7FFF;
                gControllerInputContext->a54[i] &= 0x7FFF;
            }
        }
    }
    if (D_800C5E50 == gSelectState->track) {
        D_800AFA68 += 50;
        if (D_800AFA68 >= 256) {
            D_800AFA68 = 255;
        } else {
            for (i = 0; i < 4; i++) {
                if (pad_port_disconnected(i) != 0) {
                    gControllerInputContext->a4C[i] &= 0x7FFF;
                    gControllerInputContext->a44[i] &= 0x7FFF;
                    gControllerInputContext->a54[i] &= 0x7FFF;
                }
            }
        }
    } else if (D_800AFA68 > 0) {
        D_800AFA68 -= 50;
        if (D_800AFA68 < 0) {
            D_800AFA68 = 0;
        }
    }
    drawSpinningItemGroup(D_800ADFEC, 0, ctx_buf, mtx);
}
