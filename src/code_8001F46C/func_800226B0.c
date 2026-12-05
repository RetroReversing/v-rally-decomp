#include "common.h"

typedef struct { s32 m[16]; } Matrix4;

void mtxConcat(char *parentWorld, char *local, char *world);

/* Recomputes a transform node's world matrix. A node with a parent first updates
   the parent, then world = parent->world * local. A root node just copies local
   to world once, when its dirty flag is set. */
void updateNodeWorldMatrix(char *node) {
    if (*(char **)(node + 4) != 0) {
        updateNodeWorldMatrix(*(char **)(node + 4));
        mtxConcat(*(char **)(node + 4) + 0x48, node + 8, node + 0x48);
    } else if (*(int *)node != 0) {
        *(int *)node = 0;
        *(Matrix4 *)(node + 0x48) = *(Matrix4 *)(node + 8);
    }
}
