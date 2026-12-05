#include "common.h"

s32 getTexturePack(s32, s32);
void *poolAllocListNode(s32, s32);
extern s32 gStreamList;

/* Allocates a 16-byte list node from the pool at gStreamList and stores the texture pack
 * handle for id at its +0xC field (the entry that stream_list_destroy releases). */
/* Allocates a stream list entry and stores the texture pack handle for packId in it. */ void streamAddTexturePack(s32 packId) {
    void *entry;

    entry = poolAllocListNode(gStreamList, 0x10);
    *(s32 *)((char *)entry + 0xC) = getTexturePack(packId, 0);
}
