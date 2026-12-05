#include "common.h"

extern f64 gRotUnitScale;
void eulerRotationCopyRows(f32 *);

/* Converts a packed s16 rotation (x, y, z) to degrees, scaling each axis by
 * 0x168 (360) and the constant gRotUnitScale, then passes the angles on. */
/* Converts a packed s16 rotation (x, y, z) to degrees, scaling each axis by 0x168 (360) and gRotUnitScale, then passes the angles on to eulerRotationCopyRows. */ void applyPackedRotation(s16 *packedRot) {
    f32 angleDeg[4];

    angleDeg[0] = (f32) ((f64) (packedRot[0] * 0x168) * gRotUnitScale);
    angleDeg[1] = (f32) ((f64) (packedRot[1] * 0x168) * gRotUnitScale);
    angleDeg[2] = (f32) ((f64) (packedRot[2] * 0x168) * gRotUnitScale);
    eulerRotationCopyRows(angleDeg);
}
