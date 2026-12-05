#include "common.h"

extern u8 D_800A4F88[];
extern u8 D_800A4F94[];
extern u8 D_800A4FA0[];
extern u8 D_800A4FAC[];
extern u8 D_800A4FB8[];
extern u8 D_800A4FC4[];
extern u8 D_800A4FD0[];
extern u8 D_800A4FD8[];
void *gSavedGameFiles[8] = { &D_800A4FD8, &D_800A4FD0, &D_800A4FC4, &D_800A4FB8, &D_800A4FAC, &D_800A4FA0, &D_800A4F94, &D_800A4F88 };
