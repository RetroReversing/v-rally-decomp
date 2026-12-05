#include "common.h"

s32 initBgLayerFromSprite(s32, s32, s32, s32, s32);
s32 list_nth_node(s32, s32);
extern char stream_state[];

/* Finds entry number (arg1 & 0xFFFF) in the list at stream_state+0x7672 and, if there is one,
   fills its background-layer header from owner with initBgLayerFromSprite. */
/* Finds entry number entryNum (low 16 bits) in the list at stream_state+0x7672 and, if there is one, fills its background-layer header from owner with initBgLayerFromSprite. */ void bgLayerInitFromListEntry(s32 owner, s32 entryNum) {
    s32 entryNode;

    entryNode = list_nth_node(*(s32 *)(stream_state + 0x7672), entryNum & 0xFFFF);
    if (entryNode != 0) {
        initBgLayerFromSprite(owner, entryNode, 0, 0, 0);
    }
}
