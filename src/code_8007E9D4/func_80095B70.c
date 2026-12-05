#include "common.h"

typedef struct { s32 unk0; s32 unk4; } ViBuf;
typedef struct { s16 unk0; s16 pad2; s32 pad4; ViBuf *unk8; s32 unkC; } ViState;
extern s32 osTvType; extern u8 gViStateBlock[]; extern s16 D_800A39D2; extern s32 D_800A39D4; extern s16 D_800A3A02; extern s32 D_800A3A04; extern ViState *gViModeSet; extern u8 *gViPending; extern ViState *viCurrent; extern u8 D_800A3A40[]; extern u8 D_800A3A90[]; extern u8 D_800A3AE0[]; extern volatile u32 D_A4400000; extern s32 vi_apply_context(void); extern void func_80091920(void *, s32);

/* Resets the VI state block, picks the mode set from osTvType, waits until the video
 * interface is past line 0xB, disables VI and applies the new context. */
void __osViInit()
{
    func_80091920(gViStateBlock, 0x60);
    gViPending = gViStateBlock;
    viCurrent = (ViState *) (gViStateBlock + 0x30);
    D_800A3A02 = 1;
    D_800A39D2 = 1;
    D_800A3A04 = 0x80000000;
    D_800A39D4 = 0x80000000;
    if (osTvType == 0)
        gViModeSet = (ViState *) D_800A3AE0;
    else if (osTvType == 2)
        gViModeSet = (ViState *) D_800A3A40;
    else
        gViModeSet = (ViState *) D_800A3A90;
    viCurrent->unk0 = 0x20;
    viCurrent->unkC = viCurrent->unk8->unk4;
    if ((u32) *(volatile u32 *) 0xA4400010 >= 0xB)
        do {
        } while ((u32) *(volatile u32 *) 0xA4400010 >= 0xB);
    *(volatile u32 *) 0xA4400000 = 0;
    return (void) vi_apply_context();
}
