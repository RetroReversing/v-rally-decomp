#include "common.h"

typedef struct { u8 b[8]; } Buf8;
typedef struct { s32 w[4]; } Quad;

extern int gMenuObjectPool;
extern char gOrderState[];
extern char gMenuObjectTemplate[];

s32 createRectTracker();
s32 flag_test_bit0();
s32 streamOrderInit();
void *poolAllocNode();

/* Allocates a 0x198-byte menu object from gMenuObjectPool. When active is nonzero, it copies
 * the template and position into the object, stores the id, kind and param, and creates a rect
 * tracker. When active is zero, only the tracker slot is cleared. */
void *createMenuObject(void *pos, u16 id, s32 active, s32 kind, u16 param) {
    u16 param16;
    char *tmpl;
    char *obj;
    char *dst;
    char *tmplEnd;

    param16 = param;
    if (flag_test_bit0(gOrderState + 0x7338) != 0) {
        goto skipOrderInit;
    }
    streamOrderInit();
skipOrderInit:
    obj = poolAllocNode(gMenuObjectPool, 0x198);
    if (active == 0) {
        goto clearTracker;
    }
    *(s32 *)(obj + 0x178) = createRectTracker(pos, id & 0xFFFF, 0, 0, param16);
    *(Buf8 *)(obj + 0x17C) = *(Buf8 *)pos;
    dst = obj + 0x38;
    tmpl = gMenuObjectTemplate;
    tmplEnd = tmpl + 0x140;
    *(s16 *)(obj + 0x184) = id;
    *(s16 *)(obj + 0x186) = active;
    *(s16 *)(obj + 0x188) = kind;
    *(u16 *)(obj + 0x18A) = param16;
    *(s32 *)(obj + 0x18C) = 0;
    *(s32 *)(obj + 0x190) = 0;
    do {
        *(Quad *)dst = *(Quad *)tmpl;
        tmpl += 0x10;
        dst += 0x10;
    } while (tmpl != tmplEnd);
    return obj;
clearTracker:
    *(s32 *)(obj + 0x178) = 0;
    return obj;
}
