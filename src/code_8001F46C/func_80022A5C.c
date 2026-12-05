#include "common.h"

/* Calls the handler at +0x18 of entry index in obj's 0x1C-byte entry table (table pointer at obj+0xD0), passing obj. */
void callEntryHandler(s32 index, void *obj) {
#ifdef PORT
    {
        void *tbl = *(void **)((char *)obj + 0xD0);
        void (*fn)(void *) = *(void (**)(void *))((char *)tbl + index * 0x1C + 0x18);
        fn(obj);
    }
#else
    (*(void (**)(void *))(*(s32 *)((char *)obj + 0xD0) + index * 0x1C + 0x18))(obj);
#endif
}
