#include "common.h"

extern s64 cordicAtanTable[];
extern f64 cordicRadScale;
extern f64 s64ToF64(s64);

/* CORDIC in vectoring mode: drives y to zero with 52 shift-and-add rotations
 * and accumulates the rotation angles from cordicAtanTable. The result,
 * scaled to radians by cordicRadScale, goes to *out. */
/* CORDIC vectoring mode: drives y to zero with 52 shift-add rotations and accumulates the angle, scaled to radians. */ void cordicVectorAngle(const s64 startX, const s64 startY, f64 *angleOut)
{
  s64 x = startX, y = startY;
  s64 z = 0;
  s32 i = 0;
  s64 *p = cordicAtanTable;
  s64 next;

  do
  {
    if (y >= 0)
    {
      next = x + (y >> i);
      y -= x >> i;
      z += *p;
    }
    else
    {
      next = x - (y >> i);
      y += x >> i;
      z -= *p;
    }
    x = next;
    i++;
    p++;
  }
  while (i < 52);
  *angleOut = s64ToF64(z) / cordicRadScale;
}
