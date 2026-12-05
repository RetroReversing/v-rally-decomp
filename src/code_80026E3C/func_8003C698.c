#include "common.h"

/* Copies the mode from obj's state block into obj's flag at +0x7A: mode 0 maps to 0,
 * mode 1 to 1, and larger values pass through. */
void spriteCopyModeFromState(void *obj)
{
    u32 stateMode;
    void *stateBlock;

    stateBlock = *((void **)(((char *)(*((void **)(((char *)obj) + 0xA8)))) + 0x24));
    if (stateBlock != NULL)
    {
        stateMode = *(*((u32 **)(((char *)stateBlock) + 0x50)));
        if (stateMode < 2U)
        {
            if (stateMode == 0)
            {
                *((s16 *)(((char *)obj) + 0x7A)) = 0;
            }
            else
            {
                *((s16 *)(((char *)obj) + 0x7A)) = 1;
            }
        }
        else
        {
            *((s16 *)(((char *)obj) + 0x7A)) = (s16)stateMode;
        }
    }
}
