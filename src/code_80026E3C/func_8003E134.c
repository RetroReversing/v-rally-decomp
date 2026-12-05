#include "common.h"

extern char gOrderState[];

/* Sets the object's 16-bit field at +0xE from its owner's config (offset +6 or +0x10
 * depending on the entry's kind), then finds the list node whose id matches and
 * stores that id at +0x7A. */
/* Sets the widget's 16-bit position at +0xE from its owner's config (offset +6 or +0x10 by entry kind), then finds the list node whose id matches the kind and stores that id at +0x7A. */ void widgetRefreshSelection(void *object) {
    char *widget = object;
    char *ownerObj;
    char *subItem;
    char *itemNode;
    char *cfgRec;
    u32 kindVal;
    s32 dir;
    s32 posOffset;
    s32 nodeId;

    ownerObj = *((char **) (widget + 0xA8));
    subItem = *((char **) (ownerObj + 0x24));
    if (subItem != 0) {
        itemNode = *((char **) (subItem + 0x6C));
        kindVal = *((u32 *) (itemNode + 8));
        if (kindVal >= 2) {
            cfgRec = *((char **) (ownerObj + 0x178));
            dir = -1;
            posOffset = (*((u16 *) (cfgRec + 0xA))) + 6;
        } else {
            cfgRec = *((char **) (ownerObj + 0x178));
            dir = 1;
            posOffset = (*((u16 *) (cfgRec + 0xA))) + 0x10;
        }
        *((s16 *) (widget + 0xE)) = (s16) posOffset;
        itemNode = *((char **) (gOrderState + 0x73F0));
        subItem = *((char **) itemNode);
        if (subItem != 0) {
            do {
                nodeId = *((s32 *) ((*((char **) (subItem + 0x6C))) + 8));
                if (nodeId == (s32) (kindVal + ((u32) dir))) {
                    *((s16 *) (widget + 0x7A)) = (s16) nodeId;
                    return;
                }
                subItem = *((char **) (subItem + 4));
            } while (subItem != 0);
        }
    }
}
