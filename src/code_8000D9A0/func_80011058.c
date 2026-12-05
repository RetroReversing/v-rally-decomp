#include "common.h"

typedef struct VRChannelState {
    u8 pad00[16];
    s32 volume;      /* +0x10 */
    s32 pitch;       /* +0x14 */
    s32 pan;         /* +0x18 */
    u8 pad1C[0x14];
    s32 unk30;       /* +0x30 */
    u8 pad34[0x36];
    s16 rate;        /* +0x6A, 0x1000 = unity */
} VRChannelState;

extern s32 gSlotSampleA;
extern s32 gSlotSampleB;
extern s32 gSlotSampleC;
extern s32 D_8009CE98;
extern s32 D_8009CE9C;
extern s32 D_8009CEA0;
extern char stream_state[];

/* Fills the channel state from entry `index` of the 0x4C-byte table (or from fixed defaults when
 * table is NULL), then sets the per-mode gain globals from the mode block's mode field at +0xE. */
void voiceLoadChannelState(VRChannelState *state, s32 table, s32 index)
{
    s32 value;
    s32 mode;
    s32 pan;
    char *temp;

    do
    {
        if (table != 0)
        {
            temp = (char *) (((index & 0xFFFF) * 0x4C) + table);
            state->volume = *((s32 *) (temp + 0x90));
            state->pitch = *((s32 *) (temp + 0xDC));
            pan = *((s32 *) (temp + 0x128));
            state->rate = 0x1000;
            state->unk30 = 2;
            state->pan = pan;
        }
        else
        {
            state->volume = 0x80;
            state->pitch = 0x14;
            state->pan = 5;
            state->rate = 0x1000;
            state->unk30 = 2;
        }
        state = *((VRChannelState **)(stream_state + 0x32F2));
    }
    while (0);
    mode = *((u16 *)(((char *)state) + 0xE));
    switch (mode)
    {
    case 1:
        value = -0x87;
        gSlotSampleB = value;
        gSlotSampleA = 0;
        value = 0x2B;
        break;
    case 2:
        if ((*((u16 *)(((char *)state) + 0x12))) & 1)
        {
            value = -0x56;
            D_8009CE9C = value;
            gSlotSampleB = value;
            value = 0x34;
        }
        else
        {
            value = -0x87;
            D_8009CE9C = value;
            gSlotSampleB = value;
            value = 0x2B;
        }
        D_8009CE98 = 0;
        gSlotSampleA = 0;
        D_8009CEA0 = value;
        break;
    default: return;
    }

    gSlotSampleC = value;
}
