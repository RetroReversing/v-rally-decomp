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
/* Recomputes a node's world matrix: a child first updates its parent, then world = parent->world * local; a dirty root copies local to world. */ void updateTransformWorldRecursive(Transform *transform) {
    if (transform->parent != NULL) {
        updateTransformWorldRecursive(transform->parent);
        mtxConcat((char *)&transform->parent->world, (char *)&transform->local, (char *)&transform->world);
    } else if (transform->dirty != 0) {
        transform->dirty = 0;
        transform->world = transform->local;
    }
}
