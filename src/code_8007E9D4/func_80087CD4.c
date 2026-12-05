#include "common.h"

/* Stores the byte at *src into obj's field at 0xB1 and returns the advanced source pointer. */
/* Copies the byte at srcCursor into obj's +0xB1 field and returns the cursor advanced by one. */ u8 *objReadByteAdvance(void *obj, u8 *srcCursor) {
    *(u8 *)((s8 *)obj + 0xB1) = (u8) *srcCursor;
    return srcCursor + 1;
}
