#include "common.h"

/* Transform node: 0x00 dirty flag, 0x04 parent, 0x08 local matrix, 0x48 world matrix.
 * Refreshes the world matrix: a child is re-concatenated with its parent's world matrix after the
 * parent is updated; a root copies local to world when its dirty flag is set. */
typedef struct Mtx4 { s32 m[16]; } Mtx4;
typedef struct Transform {
    s32 dirty;
    struct Transform *parent;
    Mtx4 local;
    Mtx4 world;
} Transform;

void mtxConcat(void *a, void *b, void *c);

/* Brings a transform node's world matrix up to date, updating the parent chain first; a root node copies local to world once when dirty. */ void transformUpdateWorldTreeCopy(Transform *node) {
    if (node->parent != NULL) {
        transformUpdateWorldTreeCopy(node->parent);
        mtxConcat(&node->parent->world, &node->local, &node->world);
    } else if (node->dirty != 0) {
        node->dirty = 0;
        node->world = node->local;
    }
}
