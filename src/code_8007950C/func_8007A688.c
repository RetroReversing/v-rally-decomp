#include "common.h"

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif
void *selectGetEntry(u32);
void *listAdvance(u32, void *);
extern void *gSelectState;

/* Sets the select state's byte at +0x237 to byte +0x22 of the list entry picked
 * by listAdvance(state+0x239, entry(state+0x238)->+0x28). */
void UpdateSelectedEntry(void) {
    M2C_FIELD(gSelectState, u8 *, 0x237) = (u8) M2C_FIELD(listAdvance(M2C_FIELD(gSelectState, u8 *, 0x239), (void *)(M2C_FIELD(selectGetEntry((u8)(M2C_FIELD(gSelectState, u8 *, 0x238))), void **, 0x28))), u8 *, 0x22);
}
