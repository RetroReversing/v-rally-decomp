#include "common.h"

struct M { int m[16]; };
void mtxConcat(char *a, char *b, char *c);

/* Refreshes a transform's world matrix. Layout: +0 dirty flag, +4 parent, +8 local matrix,
 * +0x48 world matrix. If it has a parent, updates the parent first and multiplies the
 * parent's world matrix by the local matrix. Otherwise, when the dirty flag is set, clears
 * it and copies the local matrix to the world matrix. */
void transform_update_parented_copy14(char *transform) {
    if (*(char **)(transform + 4) != 0) {
        transform_update_parented_copy14(*(char **)(transform + 4));
        mtxConcat(*(char **)(transform + 4) + 0x48, transform + 8, transform + 0x48);
    } else if (*(int *)transform != 0) {
        *(int *)transform = 0;
        *(struct M *)(transform + 0x48) = *(struct M *)(transform + 8);
    }
}
