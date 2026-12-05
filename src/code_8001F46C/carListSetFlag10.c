#include "common.h"

/* Walks the car list (gCarList points at the head pointer; next pointer at +4) and sets flag bit 0x10 in each car's word at +0x14. */
extern void *gCarList;

/* Walks the car list from gCarList and sets flag bit 0x10 in each car's flags word at +0x14. */ void carListSetFlag10(void) {
    void *car;

    car = *(void **)gCarList;
    if (car != NULL) {
        do {
            *(s32 *)((char *)car + 0x14) = (s32)(*(s32 *)((char *)car + 0x14) | 0x10);
            car = *(void **)((char *)car + 4);
        } while (car != NULL);
    }
}
