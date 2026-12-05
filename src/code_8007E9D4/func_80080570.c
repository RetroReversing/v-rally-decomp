#include "common.h"

void copyString(void *a, s32 b, s32 c);

/* Finds the list node whose 8-byte name key matches arg1's name. The key is copied
 * into a zeroed 8-byte buffer first. Returns the node, or NULL if none matches. */
/* Finds the list node whose 8-byte name key matches nameStr. The key is copied into a zeroed 8-byte buffer first. Returns the node, or NULL if none matches. */ void *findNodeByNameKey(void **nodeHead, s32 nameStr)
{
    char nameKey[8];
    char *cursor;
    char *cur;
    s32 keyLo;
    s32 keyHi;

    cursor = nameKey;
    do {
        *cursor = 0;
        cursor++;
    } while (cursor < nameKey + 8);
    copyString(nameKey, nameStr, 8);
    keyLo = *(s32 *)nameKey;
    keyHi = *(s32 *)(nameKey + 4);
    if (nodeHead != NULL) {
        cur = *nodeHead;
        while (cur != NULL) {
            if (keyLo == *(s32 *)(cur + 0xC) && keyHi == *(s32 *)(cur + 0x10)) {
                return cur;
            }
            cur = *(char **)(cur + 4);
        }
    }
    return NULL;
}
