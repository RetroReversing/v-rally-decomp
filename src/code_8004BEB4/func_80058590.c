#include "common.h"

extern void *gSelectState;
void *findObjectById(s32);
s32 bgLayerInitFromListEntry(s32, u8);
void stream_obj_attach_texture_pack();

/* Runs the per-tick select step: the object's field at 0x178 is passed to bgLayerInitFromListEntry
 * along with the select state's counter at 0x232, which is then incremented. */
void select_tick(void) {
    stream_obj_attach_texture_pack();
    bgLayerInitFromListEntry(*(s32 *) ((u8 *) findObjectById(0) + 0x178), *(u8 *) ((u8 *) gSelectState + 0x232));
    *(u8 *) ((u8 *) gSelectState + 0x232) = (u8) (*(u8 *) ((u8 *) gSelectState + 0x232) + 1);
}
