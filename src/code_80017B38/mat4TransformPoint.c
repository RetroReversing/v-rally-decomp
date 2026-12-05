#include "common.h"

typedef struct { f32 col[4][4]; } Mat4;

/* Transforms the point (x, y, z, 1) by the column-major 4x4 matrix mat. Writes the
   transformed x, y and z to outX, outY and outZ and divides them by the resulting w.
   Returns w, or 0 when w is 0 (outputs zeroed) or 1 (outputs left undivided). */
f32 mat4TransformPoint(Mat4 *mat, f32 x, f32 y, f32 z, f32 *outX, f32 *outY, f32 *outZ)
{
  f32 w;
  w = ((((mat->col[0][3]) * x) + ((mat->col[1][3]) * y)) + ((mat->col[2][3]) * z)) + (mat->col[3][3]);
  if (w == 0.0f)
  {
    *outX = 0.0f;
    *outY = 0.0f;
    *outZ = 0.0f;
    return 0.0f;
  }
  *outX = ((((mat->col[0][0]) * x) + ((mat->col[1][0]) * y)) + ((mat->col[2][0]) * z)) + (mat->col[3][0]);
  *outY = ((((mat->col[0][1]) * x) + ((mat->col[1][1]) * y)) + ((mat->col[2][1]) * z)) + (mat->col[3][1]);
  *outZ = ((((mat->col[0][2]) * x) + ((mat->col[1][2]) * y)) + ((mat->col[2][2]) * z)) + (mat->col[3][2]);
  if (w == 1.0f) return 0.0f;

  {
    do { *outX /= w; *outY /= w; *outZ /= w; return w; } while (0);
  }
}
