#include "common.h"

#ifdef PORT
typedef struct { uintptr_t w0, w1; } Gfx;
#else
typedef struct { u32 w0, w1; } Gfx;
#endif
typedef struct { char pad[0x14]; Gfx *gfx; } DLBuf;
typedef struct { char pad[0x38]; char mtx[0xE0]; f32 x, y, z; } Camera; /* x at 0x118 */
typedef struct { char pad[4]; u16 mode; } Config;
typedef struct { char pad[6]; u16 w; u16 h; } Tex;
typedef struct { char pad[4]; Tex **tex; } Model;
typedef struct {
    u16 active;      /* 0x00 */
    char pad2[2];
    u16 c4, c6, c8;  /* 0x04 */
    char padA[8];
    u16 texIdx;      /* 0x12 */
    char pad14[4];
    u16 size;        /* 0x18 */
    char pad1A[4];
    u8 alpha;        /* 0x1E */
    u8 pad1F;
    Model *model;    /* 0x20 */
} Entry;
typedef struct { char pad[0x54]; s32 x, y, z; } Pos;
typedef struct { char pad[0x5C]; Pos *pos; } Obj;
typedef struct { s8 a; s8 b; s16 c; s16 d; u16 e; u16 f; u16 g; } Draw;

#ifdef PORT
int abs(int);
#endif
Gfx *gfx_get_dl(DLBuf *);
void gfx_set_dl(DLBuf *, Gfx *);
void *mtx_pool_alloc(void);
void guMtxIdentF(f32 (*)[4]);
void objBuildWorldMatrix(void *, void *, f32 (*)[4]);
void gfx_push_mtx(DLBuf *, void *);
void texture_build_dl(DLBuf *, Tex *, s32);
void spriteBuildDl(DLBuf *, void *, Draw *, u16, u16);
extern char D_8009EAB0[];
extern Config *gEntList;
extern Camera *gCamera;
extern u16 D_800ADFC6[3];
extern const f64 D_800A4A50;
extern const f64 D_800A4A58;
extern s32 D_800AFA8C;

#define CLMP(v) ((v) >= 256 ? 255 : (v))
#define GCMD(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }

/* Draws a list of sprite entries for one object. `count` entries are walked
 * (every second one when `twice` is set). The first active entry opens the
 * display list and sets the tint from the colour table D_800ADFC6 (doubled,
 * clamped to 255) according to the config mode. Then, if the object is within
 * range of the camera, its transform is loaded once, and each active entry is
 * drawn with its texture and size. */
void objDrawSpriteEntries(Obj *obj, Entry *entry, s32 count, DLBuf *drawBuf, s32 arg4, u8 twice)
{
    f32 objMtx[4][4];
    Draw draw;
    Gfx *dl;
    Gfx *packet;
    void *mtxSlot;
    u8 mtxLoaded;
    u8 dlOpened;
    s32 tintR, tintG, tintB;
    u32 tintWord;
    s32 tintHi;
    s32 unusedDy, unusedDz;
    f32 objX;

    mtxLoaded = 0;
    dlOpened = 0;
    if (twice) {
        count = (u32)count >> 1;
    }
    while (count--) {
        if (entry->active != 0) {
            if (!dlOpened) {
                dl = gfx_get_dl(drawBuf);
                dlOpened = 1;
                #ifdef PORT
                GCMD(dl++, 0xDE000000, (uintptr_t)D_8009EAB0);
#else
                GCMD(dl++, 0xDE000000, (u32)D_8009EAB0);
#endif
                switch (gEntList->mode) {
                case 2:
                    GCMD(dl++, 0xFA000000, -1);
                    GCMD(dl++, 0xFB000000,
                         (((u32)({ tintR = D_800ADFC6[0] * 2; if (tintR >= 256) tintR = 255; tintR; }) & 0xFF) << 24) |
                         (((u32)({ tintG = D_800ADFC6[1] * 2; if (tintG >= 256) tintG = 255; tintG; }) & 0xFF) << 16) |
                         (((u32)({ tintB = D_800ADFC6[2] * 2; if (tintB >= 256) tintB = 255; tintB; }) & 0xFF) << 8) |
                         ((u32)entry->alpha & 0xFF));
                    break;
                case 1:
                    GCMD(dl++, 0xFA000000, -1);
                    packet = dl++;
                    packet->w0 = 0xFB000000;
                    tintR = D_800ADFC6[0] * 2;
                    if (tintR >= 256) tintR = 255;
                    tintHi = tintR << 24;
                    tintG = D_800ADFC6[1] * 2;
                    if (tintG >= 256) tintG = 255;
                    tintWord = tintHi | ((tintG & 0xFF) << 16);
                    tintB = D_800ADFC6[2] * 2;
                    if (tintB >= 256) tintB = 255;
                    packet->w1 = tintWord | ((tintB & 0xFF) << 8) | entry->alpha;
                default:
                    GCMD(dl++, 0xFB000000, entry->alpha | 0xFFFFFF00);
                    GCMD(dl++, 0xFA000000, -1);
                    break;
                }
                gfx_set_dl(drawBuf, dl);
            }
            if (!mtxLoaded) {
                mtxLoaded = 1;
                mtxSlot = mtx_pool_alloc();
                guMtxIdentF(objMtx);
                objX = obj->pos->x;
                if (!(abs((s32)(objX - gCamera->x)) < D_800A4A50)) return;
                if (!(abs((s32)((f32)obj->pos->y - gCamera->y)) < D_800A4A58)) return;
                if (!(abs((s32)((f32)obj->pos->z - gCamera->z)) < D_800A4A50)) return;
                objMtx[3][0] = objX;
                objMtx[3][1] = obj->pos->y;
                objMtx[3][2] = obj->pos->z;
                objBuildWorldMatrix(mtxSlot, gCamera->mtx, objMtx);
                gfx_push_mtx(drawBuf, mtxSlot);
            }
            if (mtxLoaded == 1) {
                D_800AFA8C++;
                texture_build_dl(drawBuf, entry->model->tex[entry->texIdx], 0);
                draw.a = 3;
                draw.b = 0;
                draw.c = entry->size * 2;
                draw.d = entry->size * 2;
                draw.e = entry->c4;
                draw.f = entry->c6;
                draw.g = entry->c8;
                spriteBuildDl(drawBuf, gCamera->mtx, &draw, entry->model->tex[0]->w, entry->model->tex[0]->h);
            }
        }
        entry++;
        if (twice) {
            entry++;
        }
    }
}
