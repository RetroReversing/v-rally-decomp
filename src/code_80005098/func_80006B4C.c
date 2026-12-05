#include "common.h"

s32 dlReserveVertices(void *, s32);
typedef struct { u32 w0; u32 w1; } GfxW;
#define SHL(v,s,w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define TRIW(a,b,c) (SHL((a)*2,16,8)|SHL((b)*2,8,8)|SHL((c)*2,0,8))
typedef struct DlCtx { u8 unk_00[0x14]; GfxW *gfx; u8 unk_18[0x58]; AddrWord vtx; u8 unk_74[4]; u16 flags; } DlCtx;
/* Field of the vertex at byte offset vtxOff in the vertex buffer. */
#define VTX_FIELD(ctx, vtxOff, fieldOff, T) (*(T *)(((char *)((vtxOff) + (ctx)->vtx)) + (fieldOff)))

/* Draws a flat quad as two triangles built from four new vertices. The first
 * call after a reset also writes the render-state setup commands. z is stored
 * in the z slot of each vertex. Returns the index of the first vertex. */
s32 dlDrawFlatQuad(DlCtx *ctx, s16 z) {
    s32 vtxOff;
    s32 vtxIndex;
    s32 i;
    GfxW *dl;
    GfxW *dl2;
    GfxW *dl3;
    GfxW *dl4;

    if (ctx->flags & 1) {
        dl = ctx->gfx;
        ctx->flags = 0U;
        ctx->gfx = dl + 1;
        dl->w0 = 0xD9C0F9FA;
        dl->w1 = 0;
        dl2 = ctx->gfx;
        ctx->gfx = dl2 + 1;
        dl2->w0 = 0xD9FFFFFF;
        dl2->w1 = 5;
        dl3 = ctx->gfx;
        ctx->gfx = dl3 + 1;
        dl3->w0 = 0xD7000000;
        dl3->w1 = 0;
        dl4 = ctx->gfx;
        ctx->gfx = dl4 + 1;
        dl4->w0 = 0xFCFFFFFF;
        dl4->w1 = 0xFFFE793C;
    }
    vtxIndex = (u16)dlReserveVertices(ctx, 4);
    vtxOff = vtxIndex * 0x10;
    VTX_FIELD(ctx, vtxOff, 4, s16) = z;
    VTX_FIELD(ctx, vtxOff, 0x14, s16) = z;
    VTX_FIELD(ctx, vtxOff, 0x24, s16) = z;
    VTX_FIELD(ctx, vtxOff, 0x34, s16) = z;
    VTX_FIELD(ctx, vtxOff, 6, s16) = 0;
    VTX_FIELD(ctx, vtxOff, 0x16, s16) = 0;
    VTX_FIELD(ctx, vtxOff, 0x26, s16) = 0;
    VTX_FIELD(ctx, vtxOff, 0x36, s16) = 0;
    VTX_FIELD(ctx, vtxOff, 0xF, u8) = 0xFF;
    VTX_FIELD(ctx, vtxOff, 0x1F, u8) = 0xFF;
    VTX_FIELD(ctx, vtxOff, 0x2F, u8) = 0xFF;
    VTX_FIELD(ctx, vtxOff, 0x3F, u8) = 0xFF;
    i = vtxIndex & 0x1F;
    {
        GfxW *_g = (ctx->gfx++);
        _g->w0 = SHL(7, 24, 8) | TRIW(i, i + 1, i + 2);
        _g->w1 = TRIW(i, i + 2, i + 3);
    }
    return vtxIndex;
}
