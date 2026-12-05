#include "common.h"

/* Calls callback(node, userArg) for each node of the list whose head is *list; nodes link through +4. */
void nodeListForEach(void **list, s32 (*callback)(void *, s32), s32 userArg) {
    void *nextNode;
    void *curNode;

    if (list != NULL) {
        curNode = *list;
        if (curNode != NULL) {
            do {
                nextNode = *(void **)((s8 *)curNode + 4);
                callback(curNode, userArg);
                curNode = nextNode;
            } while (curNode != NULL);
        }
    }
}
