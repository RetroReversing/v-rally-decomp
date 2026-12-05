#include "common.h"

/* Returns value + 1. The first argument is unused. */
/* Returns value + 1. The first argument is ignored; called through a pointer. */ int addOneIgnoreFirst(int ctx, int v) {
    return v + 1;
}
