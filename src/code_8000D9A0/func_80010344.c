#include "common.h"

s32 strCmp();
extern s32 gRegistryTable;
extern s32 D_8009B9E4;

/* Looks up name in the table at gRegistryTable, which has 3-word entries (name pointer, link, ...)
 * and ends when an entry's second word is 0. Returns the matching entry, or NULL. */
/* Looks up name in gRegistryTable, which has 3-word entries (name pointer, link, ...) and ends when an entry's link word is 0. Returns the matching entry, or NULL. */ s32 *registryFindEntry(s32 name) {
    s32 *cur;

    cur = &gRegistryTable;
    if (D_8009B9E4 == 0) {
        goto block_6;
    }
loop_1:
    if (strCmp(name, *cur) == 0) {
        goto block_3;
    }
    cur += 3;
    goto block_5;
block_3:
    return cur;
block_5:
    if (cur[1] != 0) {
        goto loop_1;
    }
block_6:
    return NULL;
}
