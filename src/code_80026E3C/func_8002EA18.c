#include "common.h"

s32 int_sqrt();

/* One Newton-Raphson step for the integer square root of `value`: refines the initial estimate
 * from int_sqrt() as estimate + (value - estimate*estimate) / (2*estimate). Returns 0 if the
 * estimate is 0. */
s32 intSqrtNewtonStep(s32 value)
{
    s32 estimate;

    estimate = int_sqrt();
    if (estimate == 0)
    {
        return 0;
    }
    if (estimate)
    {
        return estimate + (value - estimate * estimate) / (estimate * 2);
    }
    else
    {
        return estimate + (value - estimate * estimate) / (estimate * 2);
    }
}
