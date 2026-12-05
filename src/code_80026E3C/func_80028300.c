#include "common.h"

typedef struct { s32 m[16]; } Matrix4;

void mtxConcat(char *a, char *b, char *c);

/* Recomputes a transform node's world matrix. A node with a parent first updates
   the parent, then world = parent->world * local. A root node just copies local
   to world once, when its dirty flag is set. */
/* Recomputes a transform's world matrix: a child first updates its parent, then world = parent->world * local; a dirty root copies local to world. */ void updateTransformWorldParented(char *transform) {
    if (*(char **)(transform + 4) != 0) {
        updateTransformWorldParented(*(char **)(transform + 4));
        mtxConcat(*(char **)(transform + 4) + 0x48, transform + 8, transform + 0x48);
    } else if (*(int *)transform != 0) {
        *(int *)transform = 0;
        *(Matrix4 *)(transform + 0x48) = *(Matrix4 *)(transform + 8);
    }
}
