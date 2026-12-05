#include "common.h"

static inline s32 inline_fn(u8 *arg0)
{
    return *((s32 *) (arg0 + 0xDC));
}

/* Copies the parameter block at voiceParams (the bank/voice state) into the envmixer
 * state at envMix: the output gains, the per-channel rates, and the initial control values. */
void copyVoiceParamsToEnvmix(u8 *voiceParams, u8 *envMix)
{
    u8 *a3;
    s32 sp[2];
    s32 i;
    s32 off;
    u8 *new_var;
    s32 temp;
    s32 one;
    s32 half;
    a3 = voiceParams;
    temp = inline_fn(a3);
    *((s32 *) ((*((u8 **) (envMix + 0x28))) + 0x30)) = temp;
    *((s32 *) ((*((u8 **) (envMix + 0x28))) + 0x34)) = temp;
    *((s32 *) ((*((u8 **) (envMix + 0x28))) + 0x38)) = -temp;
    *((s32 *) ((*((u8 **) (envMix + 0x28))) + 0x3C)) = -temp;
    *((s32 *) ((*((u8 **) (envMix + 0x80))) + 0x38C)) = *((s32 *) (a3 + 0x128));
    *((s32 *) ((*((u8 **) (envMix + 0x80))) + 0x388)) = *((s32 *) (a3 + 0x174));
    for (i = 0; i < 4; i += 2)
    {
        ;
        new_var = *((u8 **) (envMix + 0x80));
        *((s32 *) (((*((u8 **) (envMix + 0x80))) + (i * 4)) + 0x330)) = (*((s32 *) (new_var + 0x388))) >> 1;
        *((s32 *) (((*((u8 **) (envMix + 0x80))) + (i * 4)) + 0x334)) = *((s32 *) (((*((u8 **) (envMix + 0x80))) + (i * 4)) + 0x330));
        *((s32 *) (((*((u8 **) (envMix + 0x80))) + (i * 4)) + 0x340)) = *((s32 *) (((*((u8 **) (envMix + 0x80))) + (i * 4)) + 0x330));
        *((s32 *) (((*((u8 **) (envMix + 0x80))) + (i * 4)) + 0x344)) = *((s32 *) (((*((u8 **) (envMix + 0x80))) + (i * 4)) + 0x330));
    }

    *((s32 *) ((*((u8 **) (envMix + 0x80))) + 0x388)) = *((s32 *) ((*((u8 **) (envMix + 0x80))) + 0x330));
    *((s32 *) ((*((u8 **) (envMix + 0x80))) + 0x350)) = *((s32 *) (a3 + 0x1C0));
    sp[0] = *((s32 *) (a3 + 0x20C));
    sp[1] = 0x1000 - sp[0];
    *((s32 *) ((*((u8 **) (envMix + 0x80))) + 0x374)) = 0;
    i = 0;
    *((s32 *) ((*((u8 **) (envMix + 0x80))) + 0x378)) = *((s32 *) (a3 + 0x258));
    *((s32 *) ((*((u8 **) (envMix + 0x80))) + 0x37C)) = *((s32 *) (a3 + 0x2A4));
    one = 1;
    off = 0;
    for (; i < 0xC; i++)
    {
        if (i < 4)
        {
            half = i >> 1;
            *((s32 *) (off + (u32)(*((u8 **) (envMix + 0x28))))) = 0;
            *((s32 *) ((off + (u32)(*((u8 **) (envMix + 0x28)))) + 0x10)) = 0;
            *((s32 *) ((off + (u32)(*((u8 **) (envMix + 0x80)))) + 0x364)) = sp[half];
            *((s32 *) ((off + (u32)(*((u8 **) (envMix + 0x80)))) + 0x2E0)) = 0;
        }
        else
        {
            *((s32 *) ((off + (u32)(*((u8 **) (envMix + 0x80)))) + 0x2E0)) = one;
        }
        off += 4;
    }

    *((s32 *) ((*((u8 **) (envMix + 0x80))) + 0x390)) = *((s32 *) (a3 + 0x2F0));
    *((s32 *) ((*((u8 **) (envMix + 0x80))) + 0x394)) = *((s32 *) (a3 + 0x33C));
    *((s32 *) ((*((u8 **) (envMix + 0x80))) + 0x398)) = *((s32 *) (a3 + 0x388));
}
