#include "common.h"

void *guMtxCatF(f32 *, f32 *, f32 *);
void guRotateF(f32 *, s32, f32, f32, f32);

/* Builds X, Y and Z rotation matrices from the three Euler angles, composes them, then copies
 * three floats from each of three rows into out. The copy reads 48 floats past each row of rotX
 * (past the end of that array), so the source it reads depends on the stack layout. The composed
 * matrix is not used for the output. */
void eulerRotationCopyRows(s32 *angles, f32 *out)
{
  f32 rotX[16];
  f32 rotY[16];
  f32 rotZ[16];
  f32 combined[16];
  f32 *rowSrc;
  f32 *srcElem;
  f32 *dstElem;
  f32 *outRow;
  s32 row;
  s32 col;
  guRotateF(rotX, angles[0], 1.0f, 0.0f, 0.0f);
  guRotateF(rotY, angles[1], 0.0f, 1.0f, 0.0f);
  guRotateF(rotZ, angles[2], 0.0f, 0.0f, 1.0f);
  guMtxCatF(rotZ, rotX, combined);
  guMtxCatF(combined, rotY, combined);
  outRow = out;
  row = 0;
  rowSrc = rotX;
  do
  {
    col = 0;
    do { } while (0);
    dstElem = outRow;
    srcElem = rowSrc + 48;
    do
    {
      *dstElem = *srcElem;
      srcElem++;
      col++;
      dstElem++;
    }
    while (col < 3);
    rowSrc += 4;
    row++;
    outRow += 4;
  }
  while (row < 3);
}
