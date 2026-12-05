#include "common.h"

typedef struct { int m[16]; } Matrix;
typedef struct VRTransform {
    int dirty;
    struct VRTransform *parent;
    Matrix local;
    Matrix world;
} VRTransform;
void mtxConcat(char *a, char *b, char *c);

/* Brings a transform's world matrix up to date from its parent chain. A node with a parent first updates the
 * parent, then concatenates local with the parent's world. A dirty root copies local to world. */
void transformUpdateNode(VRTransform *node) {
    if (node->parent != 0) {
        transformUpdateNode(node->parent);
        mtxConcat((char *)&node->parent->world, (char *)&node->local, (char *)&node->world);
    } else if (node->dirty != 0) {
        node->dirty = 0;
        node->world = node->local;
    }
}
