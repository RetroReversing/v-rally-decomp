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

M2C_UNK objSetFlagSlot(s32, M2C_UNK);                /* extern */
M2C_UNK copyVoiceParamsToEnvmix(s32, s32);                    /* extern */
extern s32 gMainObj;

/* Sets flag slot 3 on the main object, then copies voice params from srcObj into the envmix. */ /* Sets flag slot 3 on the main object, then passes obj and the main object to copyVoiceParamsToEnvmix. */ void markMainObjAndCopyVoice(s32 srcObj) {
    objSetFlagSlot(gMainObj, 3);
    copyVoiceParamsToEnvmix(srcObj, gMainObj);
}
