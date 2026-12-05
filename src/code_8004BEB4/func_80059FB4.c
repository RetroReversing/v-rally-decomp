#include "common.h"

void listUnlinkFree(void *node, void **pool);
extern u8 D_800C02AA[];

/* Frees every node in the linked list whose head is stored in the pool state at +0x5A7E.
 * The pool pointer is at +0x10 of that state; each node's next link is at +4. */
void poolFreeLinkedNodes(void) {
    void *head;
    void *cur;

    head = **(void ***) (*(u8 **) (D_800C02AA + 0x5A7E) + 0x10);
    if (head != NULL) {
        do {
            cur = head;
            head = *(void **) ((u8 *) cur + 4);
            listUnlinkFree(cur, *(void ***) (*(u8 **) (D_800C02AA + 0x5A7E) + 0x10));
        } while (head != NULL);
    }
}
