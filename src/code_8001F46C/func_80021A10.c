#include "common.h"

s32 objRunParentUpdate(void *);

/* Walks a singly linked list of objects (next pointer at +4), handing each one to
 * objRunParentUpdate in turn. */
/* Walks the object list starting at *listHead (next pointer at +4) and runs objRunParentUpdate on each object. */ void objListRunParentUpdates(void **listHead)
{
    void *node;

    node = *listHead;
    if (node != NULL) {
        do {
            objRunParentUpdate(node);
            node = *(void **)((s8 *)node + 4);
        } while (node != NULL);
    }
}
