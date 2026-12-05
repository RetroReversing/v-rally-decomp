#include "common.h"

extern u8 gOrderState[];

/* Copies the object's words at +0x90 and +0xDC into the s16 fields +0x70 and +0x72 of the order-state record at +0x8A28. Runs only when that record exists and the object's flags at +0x94 and +0xE0 are set. */
void orderRecordCopyFromObj(void *obj)
{
    if (*(void **)(gOrderState + 0x8A28) != NULL && *((u8 *)obj + 0x94) != 0 && *((u8 *)obj + 0xE0) != 0) {
        *(s16 *)(*(u8 **)(gOrderState + 0x8A28) + 0x70) = (s16)*(s32 *)((u8 *)obj + 0x90);
        if (*((u8 *)obj + 0xE0) != 0) {
            *(s16 *)(*(u8 **)(gOrderState + 0x8A28) + 0x72) = (s16)*(s32 *)((u8 *)obj + 0xDC);
        }
    }
}
