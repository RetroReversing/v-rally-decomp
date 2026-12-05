#include "common.h"

extern u8 gOrderState[72286];
extern u8 stream_state[66514];

/* Returns nonzero when the current stream slot's pointer chain check fails: the value read
 * through the order-state chain, XORed with 0x3A98, must be zero. */
s32 streamChainCheckFails(void)
{
    u8 *root = *(*((u8 ***) (((u8 *) gOrderState) + 0x73F0)));
    u8 *game = *((u8 **) (((u8 *) stream_state) + 0x32F2));
    s32 chain = (s32) *((s32 **) ((*((u8 **) (root + 0x6C))) + 0x24));

    s32 value;
    s32 scratch;
    scratch = *((u16 *) (game + 0xE));
    if (scratch == 2)
    {
        root = *((u8 **) (root + 4));
        if ((*((u16 *) (game + 0x1A))) == 1)
        {
            root = *((u8 **) (root + 4));
        }
        game = root;
        scratch = (s32)*((u8 **) (game + 0x6C));
        do { do { chain = *(s32 *)chain; } while (0); } while (0);
        root = (u8 *) *((s32 **) ((u8 *)scratch + 0x24));
        scratch = 0x3A98;
        if (chain != scratch)
        {
            return 1;
        }
        value = *(s32 *)root ^ scratch;
        goto done;
    }
    value = *(s32 *)chain;
    value = value ^ 0x3A98;
    done:
    return value != 0;
}
