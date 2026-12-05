#include "common.h"

/* Clears flag bit 0x4 on obj, then sets it again when the linked sub-record has bit 0x100 set in its status word at +0x14. */
void refreshObjectFlagFromLink(void *obj) {
    s32 flags;
    void *link;

    flags = *(s32 *)((char *)obj + 0x80) & ~4;
    *(s32 *)((char *)obj + 0x80) = flags;
    link = *(void **)((char *)*(void **)((char *)obj + 0xA8) + 0x24);
    if ((link != NULL) && (*(s32 *)((char *)link + 0x14) & 0x100)) {
        *(s32 *)((char *)obj + 0x80) = (s32)(flags | 4);
    }
}
