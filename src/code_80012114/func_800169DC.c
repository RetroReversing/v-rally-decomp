#include "common.h"

#ifdef PORT
typedef unsigned long gfx_word_t;
typedef struct { gfx_word_t w0, w1; } Gfx16;
#else
typedef struct { u32 w0, w1; } Gfx16;
#endif
Gfx16 *gfx_get_dl();
s32 gfx_set_dl();
extern char gRdpModeDlA[];
extern char gRdpModeDlB[];
extern char gRdpModeDlC[];
#ifdef PORT
#define GW(pkt, a, b) { Gfx16 *_g = (Gfx16 *)(pkt); _g->w0 = (a); _g->w1 = (gfx_word_t)(b); }
#else
#define GW(pkt, a, b) { Gfx16 *_g = (Gfx16 *)(pkt); _g->w0 = (a); _g->w1 = (u32)(b); }
#endif

/* Appends the RDP state commands for render mode `mode` to the current display list,
   then hands the list back to gfx_set_dl. */
void gfxAppendRdpModeCmds(s32 dlCtx, s32 mode)
{
  Gfx16 *gfx;
  gfx = gfx_get_dl();
  switch (mode)
  {
    case 0:
      GW(gfx++, 0xDE000000, gRdpModeDlA);
      break;
    case 1:
      GW(gfx++, 0xDE000000, gRdpModeDlB);
      break;
    case 2:
      GW(gfx++, 0xDE000000, gRdpModeDlA);
      GW(gfx++, 0xFC30FFFF, -0xDC8);
      GW(gfx++, 0xFA000000, 0x28282800);
      break;
    case 3:
      GW(gfx++, 0xDE000000, gRdpModeDlC);
      GW(gfx++, 0xFA000000, 0x28282800);
      GW(gfx++, 0xFC30D3FF, -0x1C8);
      break;
  }
  gfx_set_dl(dlCtx, gfx);
}
