#include "common.h"

/* Stores value into the global D_8009E290. */
extern s32 D_8009E290;

/* Stores value into the shared scale global D_8009E290 (purpose not yet confirmed). */ void setSharedScale(s32 value) {
    D_8009E290 = value;
}
