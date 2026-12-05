#include "common.h"

extern u8 D_800A4BE4[];
extern u8 D_800A4BE8[];
extern u8 D_800A4BEC[];
extern u8 D_800A4BF0[];
extern u8 D_800A4BF4[];
extern u8 D_800A4BF8[];
extern u8 D_800A4BFC[];
struct { void *f_000; u8 f_004; } gNameTable[10] = { { &D_800A4BFC, 0 }, { &D_800A4BF8, 1 }, { &D_800A4BF4, 2 }, { &D_800A4BF0, 4 }, { &D_800A4BEC, 8 }, { &D_800A4BE8, 16 }, { &D_800A4BE4, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } };
