#include "common.h"

typedef struct { u32 w0; u32 w1; } Gfx;
typedef struct {
    u8 pad00[0x14];
    Gfx *dl;
    u8 pad18[0x70 - 0x18];
    u8 *vtx;
    u8 pad74[4];
    u16 flags;
} DlCtx;

u16 dlReserveVertices();

/* Adds one 4-vertex quad to the display list. The first call also emits the
 * one-time render-state setup and sets bit 0 of ctx->flags. Each vertex gets
 * the value and colour, then a quad command references the new vertices. */
s32 dlAddColourQuad(DlCtx *ctx, s16 value, s32 colour)
{
    s32 fillColour;
    s32 baseVtx;
    s32 vtxOff;
    s32 quadBase;
    s32 hiBits;
    Gfx *cmd;
    s32 w0Base;
    s32 n2;
    Gfx *cmdFlags;
    Gfx *cmdGeom;
    Gfx *cmdFill;
    Gfx *cmdTex;
    Gfx *cmdEnd;
    u16 flags;

    fillColour = colour;
    flags = ctx->flags;
    if (!(flags & 1)) {
        cmdFlags = ctx->dl;
        ctx->flags = (u16)(flags | 1);
        ctx->dl = cmdFlags + 1;
        cmdFlags->w0 = 0xE7000000;
        cmdFlags->w1 = 0;
        cmdGeom = ctx->dl;
        ctx->dl = cmdGeom + 1;
        cmdGeom->w0 = 0xE3000A01;
        cmdGeom->w1 = 0x100000;
        fillColour = 0xFC119BFF;
        cmdFill = ctx->dl;
        ctx->dl = cmdFill + 1;
        cmdFill->w0 = 0xFC119BFF;
        cmdFill->w1 = 0xFFFEFE38;
        cmdTex = ctx->dl;
        ctx->dl = cmdTex + 1;
        cmdTex->w0 = 0xD9E0F9FA;
        cmdTex->w1 = 0;
        cmdEnd = ctx->dl;
        ctx->dl = cmdEnd + 1;
        cmdEnd->w0 = 0xD9FFFFFF;
        cmdEnd->w1 = 0x200005;
    }
    baseVtx = dlReserveVertices(ctx, 4, fillColour) & 0xFFFF;
    vtxOff = baseVtx * 0x10;
#ifdef PORT
    *(s16 *)((vtxOff + ctx->vtx) + 4) = value;
    *(s16 *)((vtxOff + ctx->vtx) + 0x14) = value;
    *(s16 *)((vtxOff + ctx->vtx) + 0x24) = value;
    *(s16 *)((vtxOff + ctx->vtx) + 0x34) = value;
    *(s16 *)((vtxOff + ctx->vtx) + 6) = 0;
    *(s16 *)((vtxOff + ctx->vtx) + 0x16) = 0;
    *(s16 *)((vtxOff + ctx->vtx) + 0x26) = 0;
    *(s16 *)((vtxOff + ctx->vtx) + 0x36) = 0;
    *(u8 *)((vtxOff + ctx->vtx) + 0xF) = 0xFF;
    *(u8 *)((vtxOff + ctx->vtx) + 0x1F) = 0xFF;
    *(u8 *)((vtxOff + ctx->vtx) + 0x2F) = 0xFF;
    *(u8 *)((vtxOff + ctx->vtx) + 0x3F) = 0xFF;
#else
    *(s16 *)((vtxOff + (s32)ctx->vtx) + 4) = value;
    *(s16 *)((vtxOff + (s32)ctx->vtx) + 0x14) = value;
    *(s16 *)((vtxOff + (s32)ctx->vtx) + 0x24) = value;
    *(s16 *)((vtxOff + (s32)ctx->vtx) + 0x34) = value;
    *(s16 *)((vtxOff + (s32)ctx->vtx) + 6) = 0;
    *(s16 *)((vtxOff + (s32)ctx->vtx) + 0x16) = 0;
    *(s16 *)((vtxOff + (s32)ctx->vtx) + 0x26) = 0;
    *(s16 *)((vtxOff + (s32)ctx->vtx) + 0x36) = 0;
    *(u8 *)((vtxOff + (s32)ctx->vtx) + 0xF) = 0xFF;
    *(u8 *)((vtxOff + (s32)ctx->vtx) + 0x1F) = 0xFF;
    *(u8 *)((vtxOff + (s32)ctx->vtx) + 0x2F) = 0xFF;
    *(u8 *)((vtxOff + (s32)ctx->vtx) + 0x3F) = 0xFF;
#endif
    quadBase = baseVtx & 0x1F;
    hiBits = quadBase << 17;
    cmd = ctx->dl;
    w0Base = hiBits | ((quadBase + 1) << 9);
    n2 = quadBase + 2;
    n2 = n2 * 2;
    ctx->dl = cmd + 1;
    cmd->w0 = (s32)((w0Base | n2) | 0x07000000);
    cmd->w1 = (s32)((hiBits | (n2 << 8)) | ((quadBase + 3) * 2));
    return baseVtx;
}
