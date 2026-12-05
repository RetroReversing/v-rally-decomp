#include "common.h"

/* Computes the square root of a single-precision floating point number using hardware instruction. */ float sqrtf(float val) { return __builtin_sqrtf(val); }
