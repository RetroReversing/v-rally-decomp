#include "common.h"

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((1 << (w)) - 1)) << (s)))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define TXL2WORDS(txls, b_txl) MAX(1, ((txls) * (b_txl) / 8))
#define CALC_DXT(width, b_txl) (((1 << 11) + TXL2WORDS(width, b_txl) - 1) / TXL2WORDS(width, b_txl))
#define gDPSetTextureImage(pkt, f, s, w, i) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w) - 1, 0, 12); _g->w1 = (u32)(i); }
#define gDPSetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) { Gfx *_g = (Gfx *)(pkt);   _g->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL(line, 9, 9) | _SHIFTL(tmem, 0, 9);   _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(palette, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4); }
#define gDPNoParam(pkt, cmd) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(cmd, 24, 8); _g->w1 = 0; }
#define gDPLoadSync(pkt) gDPNoParam(pkt, 0xE6)
#define gDPPipeSync(pkt) gDPNoParam(pkt, 0xE7)
#define gDPLoadBlock(pkt, tile, uls, ult, lrs, dxt) { Gfx *_g = (Gfx *)(pkt);   _g->w0 = _SHIFTL(0xF3, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12);   _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(MIN(lrs, 0x7FF), 12, 12) | _SHIFTL(dxt, 0, 12); }
#define gDPSetTileSize(pkt, t, uls, ult, lrs, lrt) { Gfx *_g = (Gfx *)(pkt);   _g->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12);   _g->w1 = _SHIFTL(t, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12); }
typedef struct 
{
  u32 w0;
  u32 w1;
} Gfx;

/* Emits the RDP command list that loads one texture: sets the texture image
 * (address advanced by row offset, scaled to the texel size from `texelSize`:
 * 1 = 4-bit, 2 = 8-bit (16-bit via pixel pairs), 3 = 16-bit), then the load
 * tile, the load block and the render tile, and returns the next free command. */
Gfx *gfxLoadTextureTiles(Gfx *gfx, s32 texImage, s32 format, s32 texelSize, s32 texWidth, s32 a5, s32 a6, s32 rowIndex, s32 a8, s32 texHeight, s32 palette, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt)
{
  s32 texAddr = texImage;

  switch (texelSize)
  {
    case 1:
      texAddr += rowIndex * texWidth;
      gDPSetTextureImage(gfx++, format, 2, 1, texAddr);
      gDPSetTile(gfx++, format, 2, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts);
      gDPLoadSync(gfx++);
      gDPLoadBlock(gfx++, 7, 0, 0, (((texWidth * texHeight) + 1) >> 1) - 1, CALC_DXT(texWidth, 1));
      gDPPipeSync(gfx++);
      gDPSetTile(gfx++, format, 1, ((texWidth * 1) + 7) >> 3, 0, 0, palette, cmt, maskt, shiftt, cms, masks, shifts);
      gDPSetTileSize(gfx++, 0, 0, 0, (texWidth - 1) << 2, (texHeight - 1) << 2);
      break;

    case 2:
      texAddr += (rowIndex * texWidth) * 2;
      gDPSetTextureImage(gfx++, format, 2, 1, texAddr);
      gDPSetTile(gfx++, format, 2, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts);
      gDPLoadSync(gfx++);
      gDPLoadBlock(gfx++, 7, 0, 0, (texWidth * texHeight) - 1, CALC_DXT(texWidth, 2));
      gDPPipeSync(gfx++);
      gDPSetTile(gfx++, format, 2, ((texWidth * 2) + 7) >> 3, 0, 0, palette, cmt, maskt, shiftt, cms, masks, shifts);
      gDPSetTileSize(gfx++, 0, 0, 0, (texWidth - 1) << 2, (texHeight - 1) << 2);
      break;

    case 3:
      texAddr += (rowIndex * texWidth) * 4;
      gDPSetTextureImage(gfx++, format, 3, 1, texAddr);
      gDPSetTile(gfx++, format, 3, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts);
      gDPLoadSync(gfx++);
      gDPLoadBlock(gfx++, 7, 0, 0, (texWidth * texHeight) - 1, CALC_DXT(texWidth, 4));
      gDPPipeSync(gfx++);
      gDPSetTile(gfx++, format, 3, ((texWidth * 2) + 7) >> 3, 0, 0, palette, cmt, maskt, shiftt, cms, masks, shifts);
      gDPSetTileSize(gfx++, 0, 0, 0, (texWidth - 1) << 2, (texHeight - 1) << 2);
      break;
  }
  return gfx;
}
