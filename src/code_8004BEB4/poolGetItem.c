#include "common.h"

/* Returns entry `index` of a pool. The item table pointer is stored at pool word 1. */
void *poolGetItem(void **pool, s32 index) { return ((void **)pool[1])[index]; }
