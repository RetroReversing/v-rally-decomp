#include "common.h"

typedef struct Mtx4 { s32 m[16]; } Mtx4;

typedef struct Transform {
    s32 dirty;
    struct Transform *parent;
    Mtx4 local;
    Mtx4 world;
} Transform;

void mtxConcat(char *a, char *b, char *c);

/* Brings a transform node's world matrix up to date. A node with a parent first
 * brings the parent up to date, then sets world = parent->world * local. A root
 * node copies local to world once, when its dirty flag is set. */
void transformUpdateWorldChain(Transform *node) {
    if (node->parent != NULL) {
        transformUpdateWorldChain(node->parent);
        mtxConcat((char *)&node->parent->world, (char *)&node->local, (char *)&node->world);
    } else if (node->dirty != 0) {
        node->dirty = 0;
        node->world = node->local;
    }
}
