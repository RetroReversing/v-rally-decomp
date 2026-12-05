#include "common.h"

s32 stream_obj_free(s32);
void *list_find_node(void **, u8 *);
s32 heapReleaseStub(void **);
s32 listUnlinkFree(void *, void *);
extern char gRectSetNameCont[];

/* Looks up the entry named gRectSetNameCont in the list at owner+0x28. If it
 * exists, releases its object (stream_obj_free), calls heapReleaseStub on the
 * owner and unlinks and frees the entry. */
void releaseNamedRectSet(void *owner)
{
    u8 *list;
    void *entry;

    list = (u8 *) owner + 0x28;
    entry = list_find_node((void **) (list), (u8 *) (&gRectSetNameCont));
    if (entry != NULL)
    {
        stream_obj_free(*(s32 *) ((u8 *) **(void ***) ((u8 *) entry + 0x10) + 0x10));
        heapReleaseStub(*(void ***) ((u8 *) entry + 0x10));
        listUnlinkFree(entry, list);
    }
}
