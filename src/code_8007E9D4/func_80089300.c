#include "common.h"

extern f64 D_800A6D48;
extern f64 D_800A6D50;
extern f64 D_800A6D58;
extern f64 D_800A6D60;
extern f64 D_800A6D68;
extern f64 D_800A6D70;
extern f64 D_800A6D78;
extern f64 D_800A6D80;
extern f64 D_800A6D88;
extern f64 D_800A6D90;
extern f64 D_800A6D98;
extern f64 D_800A6DA0;
extern f64 D_800A6DA8;
extern f64 D_800A6DB0;
/* Approximates a special function of x with polynomials: returns 1 at x == 0, a degree-6 polynomial
 * in x for x > 0, and 1 / (degree-6 polynomial in |x|) for x < 0. */
/* Polynomial approximation of a special function: 1 at x == 0, a degree-6 polynomial for x > 0, and 1 / polynomial(|x|) for x < 0. */ f32 approxSpecialFunc(f32 x)
{
  f32 xQuad;
  f32 xSq;
  if (x == 0.0f)
  {
    return 1.0f;
  }
  if (x > 0.0f)
  {
    xSq = x * x;
    return x * D_800A6D80 + D_800A6DA0 + xSq * D_800A6D88 + (xSq * x) * D_800A6D90
         + (xSq * xSq) * D_800A6D98 + ((xSq * xSq) * x) * D_800A6DA8 + ((xSq * xSq) * xSq) * D_800A6DB0;
  }
  x = -x;
  xSq = x * x;
  xQuad = xSq * xSq;
  return D_800A6D68 / (x * D_800A6D48 + D_800A6D68 + xSq * D_800A6D50 + (xSq * x) * D_800A6D58
         + xQuad * D_800A6D60 + (xQuad * x) * D_800A6D70 + (xQuad * xSq) * D_800A6D78);
}
