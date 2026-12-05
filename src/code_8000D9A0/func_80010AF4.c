#include "common.h"

#ifdef PORT
typedef struct {
    uintptr_t w0;
    uintptr_t w1;
} Gfx;
#else
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

s32 view_get_ctx_id(s32);
void *gfx_get_dl(s32);
s32 gfx_set_dl(s32, void *);
void *findObjectById(u32);
s32 guMtxIdent(void *);
extern u8 *gRecords;
extern u8 gIdentityMtx[];

/* For each object in the record table, emits a G_MOVEWORD, a matrix load of the identity matrix, and a
 * pipe sync into that object's view display list. */
void emitIdentityMtxForObjects(void) {
    u8 *object;
    Gfx *dl;
    Gfx *moveCmd;
    Gfx *matCmd;
    u8 *identityMtx;
    s32 ctxId;
    u8 objCount;
    u32 objId;

    objCount = (*(u16 *)(gRecords + 0xE) * 2) & 0xFF;
    objId = 1;
    if (objCount != 0) {
        identityMtx = gIdentityMtx;
        do {
            object = findObjectById(objId);
            objId += 1;
            ctxId = view_get_ctx_id(*(s32 *)(object + 0x178));
            dl = gfx_get_dl(ctxId);
            guMtxIdent(identityMtx);
            moveCmd = dl++;
            moveCmd->w0 = 0xDB0E0000;
            moveCmd->w1 = *(u16 *)(object + 0x104);
            matCmd = dl++;
            matCmd->w0 = 0xDA380003;
#ifdef PORT
            matCmd->w1 = (uintptr_t)identityMtx;
#else
            matCmd->w1 = (u32)identityMtx;
#endif
            dl->w0 = 0xE7000000;
            dl->w1 = 0;
            gfx_set_dl(ctxId, dl + 1);
        } while (objCount >= objId);
    }
}
