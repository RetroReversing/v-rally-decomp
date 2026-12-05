#include "common.h"

/* Calls the handler at +0xC of entry index in the 0x1C-byte table at obj+0xD0, passing (param, obj). */
void callObjTableHandler(s32 index, s32 param, void *obj) {
    AddrWord table = *(AddrWord *)((u8 *)obj + 0xD0);
    void (*handler)(s32, void *) = (void (*)(s32, void *))(*(AddrWord *)(table + index * 0x1C + 0xC));
    handler(param, obj);
}
