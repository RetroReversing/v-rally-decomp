#include "common.h"

void vec3CrossFixed(s32 *, s32 *, s32 *);
/* Fixed-point cross product: writes lhs x rhs into result, in the same fixed-point format as the inputs. */ void vec3Cross(s32 *lhs, s32 *rhs, s32 *result) { vec3CrossFixed(lhs,rhs,result); }
