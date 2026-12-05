#include "common.h"

s32 heapReleaseStub(void **);
s32 streamReleaseEntry(s32);

/* Releases every entry in the list headed by *list (each entry's id is at +0xA4, the next
 * link at +4), then frees the list header itself. */
/* Releases every stream entry in the list headed by *listHead (each entry's id at +0xA4, next link at +4), then frees the list header. */ void releaseStreamEntryList(void **listHead) {
    void *entry;

    entry = *listHead;
    if (entry != NULL) {
        do {
            streamReleaseEntry(*(s32 *)((char *)entry + 0xA4));
            entry = *(void **)((char *)entry + 4);
        } while (entry != NULL);
    }
    heapReleaseStub(listHead);
}
