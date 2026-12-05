#include "common.h"

extern s32 D_9B830;
extern s32 D_9B928;
extern s32 D_9B948;

/* Appends four 8-byte display list words to the list cursor *dl: a G_MOVEWORD 0xDB060000
 * with a null pointer, then three G_DL (0xDE, push) entries that call the sub-lists at
 * D_9B948, D_9B830 and D_9B928. Advances *dl past the four words. */
/* Appends four 8-byte display list words to the list cursor *dlCursor: a G_MOVEWORD 0xDB060000 with a null pointer, then three G_DL (0xDE, push) entries that call the sub-lists at D_9B948, D_9B830 and D_9B928. Advances *dlCursor past the four words. */ void viewGfxAppendSetupDl(void **dlCursor) {
    void *w0;
    void *callA;
    void *callB;
    void *callC;

    w0 = *dlCursor;
    *dlCursor = w0 + 8;
    *(s32 *)(w0 + 0) = 0xDB060000;
    *(void **)(w0 + 4) = NULL;
    callA = *dlCursor;
    *dlCursor = callA + 8;
    *(s32 *)(callA + 0) = 0xDE000000;
    *(s32 **)(callA + 4) = &D_9B948;
    callB = *dlCursor;
    *dlCursor = callB + 8;
    *(s32 *)(callB + 0) = 0xDE000000;
    *(s32 **)(callB + 4) = &D_9B830;
    callC = *dlCursor;
    *dlCursor = callC + 8;
    *(s32 *)(callC + 0) = 0xDE000000;
    *(s32 **)(callC + 4) = &D_9B928;
}
