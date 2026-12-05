#include "common.h"

extern s16 g_obj_state_copy;
extern f64 gObjStateScale;

/* Blends the f32 state block `state` against `prevState`: slot 14 becomes the difference of the two,
 * slot 15 drops by prevState[15] minus a scalar from g_obj_state_copy, slot 16 drops by prevState[16], and the
 * slots 2, 7 and 12 are rescaled by gObjStateScale. */
void objBlendState(f32 *state, f32 *prevState) {
    f32 pos = state[14];
    f32 prevPos = prevState[14];
    f64 scaled2 = (f64)state[2] * gObjStateScale;
    f32 scalar = g_obj_state_copy;
    f64 scaled7 = (f64)state[7] * gObjStateScale;

    state[14] = pos - prevPos;
    state[15] -= prevState[15] - scalar;
    {
        f64 scaled12 = (f64)state[12] * gObjStateScale;
        state[16] -= prevState[16];
        state[2] = scaled2;
        state[7] = scaled7;
        state[12] = scaled12;
    }
}
