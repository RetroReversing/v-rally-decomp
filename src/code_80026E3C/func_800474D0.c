#include "common.h"

typedef struct Mtx4 { s32 m[16]; } Mtx4;

typedef struct Transform {
    s32 dirty;
    struct Transform *parent;
    Mtx4 local;
    Mtx4 world;
} Transform;

void mtxConcat(char *a, char *b, char *c);

/* Recomputes a node's world matrix. A node with a parent first updates the parent,
 * then multiplies the parent's world matrix by its own local matrix. A root node
 * copies its local matrix into the world matrix when its dirty flag is set. */
/* Same as transformUpdateTree: updates a transform node's world matrix from its parent chain, copying local to world for roots. */ void updateTransformWorldFromParent(Transform *node) {
    if (node->parent != NULL) {
        updateTransformWorldFromParent(node->parent);
        mtxConcat((char *)&node->parent->world, (char *)&node->local, (char *)&node->world);
    } else if (node->dirty != 0) {
        node->dirty = 0;
        node->world = node->local;
    }
}
