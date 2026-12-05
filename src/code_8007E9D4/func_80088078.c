#include "common.h"

/* Stores the byte at *src into offset 0xC2 of obj and returns the next source byte pointer. */
/* Copies the next source byte into the u8 field at offset 0xC2 of obj and returns the advanced source pointer. */ void *objReadByteC2(void *obj, u8 *src) {
    *(u8 *)((s8 *)obj + 0xC2) = (u8) *src;
    return src + 1;
}
