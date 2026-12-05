#include "common.h"

extern u8 D_800A4F20[];
extern u8 D_800A4F28[];
void *list_find_node(void **, u8 *);
void list_for_each(void *, void (*)(void *));
extern void setupScaledObject(void *);

/* Resets the two stream nodes of the object at obj+0x28. The "sprite" node's list gets
 * setupScaledObject called on each entry. The "direct" node's sub-object gets its +0x08 word
 * cleared, +0x30 set to 1, +0x60 cleared, +0x6A set to 0x1000 and bit 1 set at +0x68. */
#ifdef PORT
void objResetStreamNodes(void *obj) {
#else
void objResetStreamNodes(s32 obj) {
#endif
#ifdef PORT
    u8 *listHead;
#else
    s32 listHead;
#endif
    void *spriteNode;
    void *directNode;
    void *directSub;
    void *directObj;

#ifdef PORT
    listHead = (u8 *)obj + 0x28;
#else
    listHead = obj + 0x28;
#endif
    spriteNode = list_find_node((void **)(listHead), D_800A4F20);
    if (spriteNode != NULL) {
        list_for_each(*(void **)((s8 *)spriteNode + 0x10), &setupScaledObject);
    }
    directNode = list_find_node((void **)(listHead), D_800A4F28);
    if (directNode != NULL) {
        directSub = *(void **)((s8 *)directNode + 0x10);
        directObj = *(void **)((s8 *)directSub + 0);
        *(s32 *)((s8 *)directSub + 8) = 0;
        *(s32 *)((s8 *)directObj + 0x30) = 1;
        *(s32 *)((s8 *)directObj + 0x60) = 0;
        *(s16 *)((s8 *)directObj + 0x6A) = 0x1000;
        *(u16 *)((s8 *)directObj + 0x68) = (u16)(*(u16 *)((s8 *)directObj + 0x68) | 1);
    }
}
