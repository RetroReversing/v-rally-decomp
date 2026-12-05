#include "common.h"

void *textObjGet(u32);

/* Reads two 16-bit fields (offsets 6 and 8) of the text object with the given id. */
/* Reads the 16-bit fields at offsets 6 and 8 of the text object with the given id. */ void getTextObjHalfwords(s32 id, u16 *outAt6, u16 *outAt8) {
    void *textObj;

    textObj = textObjGet(id);
    *outAt6 = *(u16 *)((s8 *)textObj + 6);
    *outAt8 = *(u16 *)((s8 *)textObj + 8);
}
