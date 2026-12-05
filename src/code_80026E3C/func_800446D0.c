#include "common.h"

extern s32 D_800B5B48;
extern char gOrderState[];
extern char gRectSetNameCont[];
void select_step_menu();
void releaseNamedRectSet();
s32 rectSetCreate();
s32 rectSetSetItemPos();
void rectSetSetScale(s32, f32, f32, f32);
void *list_find_node(void **, u8 *);
void *named_entry_find_or_add();
void *poolAllocNode();

/* Finds or creates this object's rect-set record (at obj+0x28, from the shared table), then
 * resets its state, stores the rect set id from D_800B5B48, and sets the rect colour. */
/* Finds or creates this object's rect-set record (at +0x28, keyed by gRectSetNameCont), resets its state, and sets the rect set id and colour. */ void initObjectRectSet(char *owner) {
    char *rectRec;
    char *foundNode;
    s32 rectSetId;

    rectRec = owner + 0x28;
    foundNode = list_find_node((void **)(rectRec), (u8 *)(gRectSetNameCont));
    if (foundNode != NULL) {
        goto block_5;
    }
    rectRec = poolAllocNode(named_entry_find_or_add(rectRec, select_step_menu, releaseNamedRectSet, gRectSetNameCont, 0), 0x18);
    goto block_6;
block_5:
    rectRec = *(char **)(*(char **)(foundNode + 0x10));
block_6:
    rectRec[0xE] = 1;
    rectRec[0xF] = 0;
    rectSetId = D_800B5B48;
    *(s16 *)(rectRec + 0xC) = 0;
    *(s32 *)(rectRec + 0x14) = rectSetId;
    *(s32 *)(rectRec + 0x10) = rectSetCreate(rectSetId);
    rectSetSetScale(*(s32 *)(rectRec + 0x10), 1.0f, 1.0f, 1.0f);
    rectSetSetItemPos(*(s32 *)(rectRec + 0x10), 0x80, 0x33);
}
