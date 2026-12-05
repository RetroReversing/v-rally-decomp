#include "common.h"

/* Copies the byte at src into obj's field at +0xCC and returns src advanced by one. */
u8 *objCopyByteToField(void *obj, u8 *src) {
    *(u8 *)((s8 *)obj + 0xCC) = (u8) *src;
    return src + 1;
}
