#include "common.h"

s32 flag_test_bit0(void *);
s32 flag_clear_bit0(void *);
s32 nodeListRunCallbacks(void *);
s32 listUnlinkFree(s32, void *);
s32 heapReleaseBlock(void *);
s32 list_for_each(void *, void *);
extern void *gMenuObjectPool;
extern char D_800B5B88[];
extern s32 streamObjFreeChild;

/* Tears down the active list at gMenuObjectPool if D_800B5B88 is ready: drains the pending
 * count at +0x28 of every node (following the +4 next link), releases the list, clears
 * gMenuObjectPool and closes D_800B5B88. Returns 1 when it ran, 0 otherwise. */
s32 streamOrderCallback(void)
{
    char *node;

    if (flag_test_bit0(D_800B5B88) != 0) {
        node = *(char **)gMenuObjectPool;
        if (node != NULL) {
            do {
                nodeListRunCallbacks(node + 0x28);
                if (*(s32 *)(node + 0x28) != 0) {
                    do {
                        listUnlinkFree(*(s32 *)(node + 0x28), node + 0x28);
                    } while (*(s32 *)(node + 0x28) != 0);
                }
                node = *(char **)(node + 4);
            } while (node != NULL);
        }
        list_for_each(gMenuObjectPool, &streamObjFreeChild);
        heapReleaseBlock(gMenuObjectPool);
        gMenuObjectPool = NULL;
        flag_clear_bit0(D_800B5B88);
        return 1;
    }
    return 0;
}
