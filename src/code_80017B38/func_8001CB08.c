#include "common.h"

/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK objBuildDrawBlock(s32, s32);                    /* extern */
M2C_UNK objSetFlagSlot(s32, M2C_UNK);                /* extern */
extern s32 gMainObj;

/* Flags slot 7 on the main object, then builds its draw block from src_obj. */ void main_obj_setup(s32 src_obj) {
    objSetFlagSlot(gMainObj, 7);
    objBuildDrawBlock(src_obj, gMainObj);
}
