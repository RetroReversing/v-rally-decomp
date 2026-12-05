#include "common.h"

extern u8 D_80000450[];
extern u8 D_80001DE0[];
extern u8 D_8009A720[];
extern u8 D_8009AD70[];
extern u8 D_8009B190[];
void *D_8009B6F4[11] = { &D_8009AD70, (u8 *)&D_80001DE0 + 0xE20, &D_8009AD70, (u8 *)&D_80001DE0 + 0x21B0, &D_8009B190, (u8 *)&D_80001DE0 + 0xE20, &D_8009AD70, (u8 *)&D_80001DE0 + 0xE20, &D_8009AD70, &D_80000450, &D_8009A720 };
