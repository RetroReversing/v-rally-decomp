#include "common.h"

extern s32 gSceneSlot1;
extern s32 obj_get_owner(s32);
extern void draw_screen_pixel(s32, s32, s16, s32);
#define PACK_RGB5551(r, g, b) (((((r) << 8) & 0xF800) | (((g) << 3) & 0x7C0) | (((b) >> 2) & 0x3E)) | 1)
/* Draws a Gouraud-shaded line from (x0,y0) to (x1,y1) with Bresenham stepping.
 * The colour is interpolated from (r0,g0,b0) to (r1,g1,b1) and packed to RGB5551. */
/* Draws a Gouraud-shaded line from (x0,y0) to (x1,y1) with Bresenham stepping, interpolating the colour from (r0,g0,b0) to (r1,g1,b1) and packing it to RGB5551. */ void drawGouraudLine(s32 x0, s32 y0, s32 x1, s32 y1, u8 r0, u8 g0, u8 b0, u8 r1, u8 g1, u8 b1)
{
  s32 owner;
  s32 dx;
  s32 dy;
  s32 error;
  s32 errMinorStep;
  s32 errMajorStep;
  s32 stepDir;
  s32 tmp;
  u8 curRed;
  u8 curGreen;
  u8 curBlue;
  u8 dRed;
  u8 dGreen;
  u8 dBlue;
  owner = obj_get_owner(gSceneSlot1);
  dx = x1 - x0;
  dy = y1 - y0;
  dx = __builtin_abs(dx);
  dy = __builtin_abs(dy);
  curRed = r0;
  curGreen = g0;
  curBlue = b0;
  if (dx >= dy)
  {
    dRed = (r1 - curRed) / dx;
    dGreen = (g1 - curGreen) / dx;
    dBlue = (b1 - curBlue) / dx;
    if (x1 < x0)
    {
      tmp = x1;
      x1 = x0;
      x0 = tmp;
      tmp = y1;
      y1 = y0;
      y0 = tmp;
    }
    stepDir = (y0 < y1) ? (1) : (-1);
    error = 2 * dy - dx;
    errMinorStep = 2 * dy;
    errMajorStep = 2 * (dy - dx);
    draw_screen_pixel(x0, y0, PACK_RGB5551(curRed, curGreen, curBlue), owner);
    curRed = r0 + dRed;
    curGreen = g0 + dGreen;
    curBlue = b0 + dBlue;
    for (x0++; x0 <= x1; x0++)
    {
      if (error < 0)
      {
        error += errMinorStep;
      }
      else
      {
        error += errMajorStep;
        y0 += stepDir;
      }
      draw_screen_pixel(x0, y0, PACK_RGB5551(curRed, curGreen, curBlue), owner);
      curRed += dRed;
      curGreen += dGreen;
      curBlue += dBlue;
    }

  }
  else
  {
    dRed = (r1 - curRed) / dy;
    dGreen = (g1 - curGreen) / dy;
    dBlue = (b1 - curBlue) / dy;
    if (y1 < y0)
    {
      tmp = x1;
      x1 = x0;
      x0 = tmp;
      tmp = y1;
      y1 = y0;
      y0 = tmp;
    }
    stepDir = (x0 < x1) ? (1) : (-1);
    error = 2 * dx - dy;
    errMinorStep = 2 * dx;
    errMajorStep = 2 * (dx - dy);
    draw_screen_pixel(x0, y0, PACK_RGB5551(curRed, curGreen, curBlue), owner);
    curRed = r0 + dRed;
    curGreen = g0 + dGreen;
    curBlue = b0 + dBlue;
    for (y0++; y0 <= y1; y0++)
    {
      if (error < 0)
      {
        error += errMinorStep;
      }
      else
      {
        error += errMajorStep;
        x0 += stepDir;
      }
      draw_screen_pixel(x0, y0, PACK_RGB5551(curRed, curGreen, curBlue), owner);
      curRed += dRed;
      curGreen += dGreen;
      curBlue += dBlue;
    }

  }
}
