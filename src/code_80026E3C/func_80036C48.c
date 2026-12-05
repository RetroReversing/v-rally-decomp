#include "common.h"

typedef struct { u8 v[6]; } Bytes6;
typedef struct { u8 v[6][3]; } Bytes18;
extern Bytes6 hudTintTable;
extern Bytes6 hudAlphaTable;
extern Bytes18 hudRgbTable;
extern void *gHudSpritePool;
typedef struct { u8 pad[4]; void **data; } Res;
typedef struct { u8 pad[0x10]; u8 obj[0x94]; Res *res; } Obj;
typedef struct { u8 pad[0xC]; Obj *obj; s16 x; s16 y; u8 a; u8 b; u8 r; u8 g; u8 bl; } Spr;
extern void *pool_alloc_cleared_node(void);
extern Spr *poolAllocNode(void *, s32);
extern Res *getTexturePack(void *, s32);
extern Obj *poolAlloc(s32, s32);
extern void setupTextureObj(void *, void *, s32, s32, s32, s32, s32);

/* Builds the HUD sprite set for the results screen: two fixed sprites at the top of the
   screen (resources at +0x2AC and +0x390), five sprites from +0x2F8 and one from +0x344,
   each tinted from the per-index alpha/colour tables. */
void buildResultsHudSprites(u8 *hudData)
{
    Bytes6 tintTable;
    Bytes6 alphaTable;
    Bytes18 rgbTable;
    u8 i;

    tintTable = hudTintTable;
    alphaTable = hudAlphaTable;
    rgbTable = hudRgbTable;
    gHudSpritePool = pool_alloc_cleared_node();

    {
        Spr *spr;
        Res *res;
        Obj *obj;
        spr = poolAllocNode(gHudSpritePool, 28);
        res = getTexturePack(hudData + 0x2AC, 0);
        obj = poolAlloc(6, 176);
        spr->obj = obj;
        obj->res = res;
        setupTextureObj(spr->obj->obj, *res->data, 1, 0, 0, 0, 0);
        spr->a = 100;
        spr->b = 0;
        spr->r = 255;
        spr->g = 255;
        spr->bl = 255;
        spr->x = 128;
        spr->y = 128;
    }
    {
        Spr *spr;
        Res *res;
        Obj *obj;
        spr = poolAllocNode(gHudSpritePool, 28);
        res = getTexturePack(hudData + 0x390, 0);
        obj = poolAlloc(6, 176);
        spr->obj = obj;
        obj->res = res;
        setupTextureObj(spr->obj->obj, *res->data, 1, 0, 0, 0, 0);
        spr->x = 0;
        spr->y = 0;
        spr->a = 100;
        spr->b = 0;
        spr->r = 255;
        spr->g = 255;
        spr->bl = 255;
    }
    for (i = 0; i < 5; i++) {
        Spr *spr;
        Res *res;
        Obj *obj;
        res = getTexturePack(hudData + 0x2F8, 0);
        spr = poolAllocNode(gHudSpritePool, 28);
        obj = poolAlloc(6, 176);
        spr->obj = obj;
        obj->res = res;
        setupTextureObj(spr->obj->obj, *res->data, 1, 0, 0, 0, 0);
        spr->x = 0;
        spr->y = 0;
        spr->a = alphaTable.v[i];
        spr->b = tintTable.v[i];
        spr->r = rgbTable.v[i][0];
        spr->g = rgbTable.v[i][1];
        spr->bl = rgbTable.v[i][2];
    }
    {
        Spr *spr;
        Res *res;
        Obj *obj;
        spr = poolAllocNode(gHudSpritePool, 28);
        res = getTexturePack(hudData + 0x344, 0);
        obj = poolAlloc(6, 176);
        spr->obj = obj;
        obj->res = res;
        setupTextureObj(spr->obj->obj, *res->data, 1, 0, 0, 0, 0);
        spr->x = 0;
        spr->y = 0;
        spr->a = alphaTable.v[i];
        spr->b = tintTable.v[i];
        spr->r = rgbTable.v[i][0];
        spr->g = rgbTable.v[i][1];
        spr->bl = rgbTable.v[i][2];
    }
}
