#include "common.h"

typedef struct { int m[16]; } Matrix;
typedef struct VRTransform {
    int dirty;
    struct VRTransform *parent;
    Matrix local;
    Matrix world;
} VRTransform;
void mtxConcat(char *a, char *b, char *c);

/* Same as TransformUpdate: brings a transform's world matrix up to date from its parent chain,
 * or copies local to world for a dirty root node. */
/* Brings a transform's world matrix up to date from its parent chain, or copies local to world for a dirty root. */ void updateTransformWorldChain(VRTransform *transform) {
    if (transform->parent != 0) {
        updateTransformWorldChain(transform->parent);
        mtxConcat((char *)&transform->parent->world, (char *)&transform->local, (char *)&transform->world);
    } else if (transform->dirty != 0) {
        transform->dirty = 0;
        transform->world = transform->local;
    }
}
