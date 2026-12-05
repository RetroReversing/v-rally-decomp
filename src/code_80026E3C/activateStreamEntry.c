#include "common.h"

extern s8 D_800ADFA8;
void *list_find_node(void **, u8 *);
s32 *findEntryById();
extern s32 gPadFlags;
extern char D_800A4DEC[];
extern char gOrderState[];
extern char stream_state[];

/* Marks the stream's current entry as active (bit 0 set, bit 1 cleared), clears the 0x40 flag on every
 * node of the list at gOrderState+0x72FC, clears the 0x02 flag on the matching stream entry, and sets
 * gPadFlags bit 0 while clearing bit 7. */
/* Marks the stream's current entry active, clears the 0x40 flag on every list node and the 0x02 flag on the matching entry, and sets gPadFlags bit 0. */ void activateStreamEntry(void)
{
    s32 *streamEntry;
    s32 *innerEntry;
    void *foundItem;
    void *listNode;
    streamEntry = findEntryById(*(void **)(*(char **)(stream_state + 0x326A) + 0x24));
    streamEntry[4] = (streamEntry[4] & ~2) | 1;
    listNode = **(void ***)(gOrderState + 0x72FC);
    D_800ADFA8 = 0;
    while (listNode != NULL) {
        *(u16 *)((char *)listNode + 0x20) &= 0xFFBF;
        foundItem = list_find_node((void **)((char *)listNode + 0x28), (u8 *)(D_800A4DEC));
        if (foundItem != NULL) {
            foundItem = *(void **)((char *)foundItem + 0x10);
            innerEntry = *(s32 **)foundItem;
            innerEntry = *(s32 **)((char *)innerEntry + 4);
            *(u16 *)((char *)innerEntry + 0x68) &= 0xFFFD;
        }
        listNode = *(void **)((char *)listNode + 4);
    }
    gPadFlags = (gPadFlags & ~0x80) | 1;
}
