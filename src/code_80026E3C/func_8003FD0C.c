#include "common.h"

extern u8 *gRecords;
extern struct O *gCamera;
typedef struct R
{
  u8 pad[8];
  u16 x;
  u16 y;
  u16 w;
  u16 h;
} R;
typedef struct O
{
  u8 pad[0x178];
  R *r;
} O;
extern u8 stream_state[];
O *findObjectById();
void gfx_draw_fill_rect();

/* Draws the viewport divider bar while the record state at gRecords+14 is 2. viewIndex picks
 * the view (0 uses view 5, otherwise view 6). If bit 0 of the flags at gRecords+18 is
 * set, it draws a horizontal bar across the middle of the view, with an end cap at the
 * right. Otherwise it draws a vertical bar at the view's centre. */
void drawViewportDivider(s32 viewIndex)
{
  s16 bar[4];
  u8 barColor[4];
  barColor[0] = 0;
  barColor[1] = 0;
  barColor[2] = 0;
  barColor[3] = 255;
  if (*(u16 *)(gRecords + 14) == 2)
  {
    if (!(viewIndex & 0xFF))
      gCamera = findObjectById(5);
    else
      gCamera = findObjectById(6);
    if (*(u16 *)(gRecords + 18) & 1)
    {
      bar[0] = gCamera->r->x + 32;
      bar[1] = gCamera->r->y + (s16)gCamera->r->h / 2 - 1;
      bar[2] = gCamera->r->w - 32;
      bar[3] = gCamera->r->y + (s16)gCamera->r->h / 2 + 1;
      gCamera = findObjectById(5);
      gfx_draw_fill_rect(gCamera->r, bar, barColor);
      bar[0] = gCamera->r->x + gCamera->r->w - 32;
      bar[1] = gCamera->r->y;
      bar[2] = gCamera->r->x + gCamera->r->w - 16;
      bar[3] = gCamera->r->h;
      gfx_draw_fill_rect(gCamera->r, bar, barColor);
    }
    else
    {
      bar[0] = gCamera->r->x + (s16)gCamera->r->w / 2 - 1;
      bar[1] = gCamera->r->y;
      bar[2] = gCamera->r->x + (s16)gCamera->r->w / 2 + 1;
      bar[3] = gCamera->r->h;
      gfx_draw_fill_rect(gCamera->r, bar, barColor);
    }
  }
}
