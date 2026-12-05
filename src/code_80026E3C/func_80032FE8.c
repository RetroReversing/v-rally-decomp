#include "common.h"

/* Walks a ring of linked objects (next at +0x5C). For each object with a partner at +0x58, computes a weighted average of the two endpoints' bytes and writes it back to both. */
/* Walks a ring of linked objects; for each with a partner at +0x58, blends the two endpoints' bytes by weight and writes the average back to both. */ void blendLinkedObjectBytes(void *ringStart)
{
    s32 avg;
    s32 weightA;
    s32 weightB;
    char *node;
    char *ringHead;
    s32 flagsA;
    s32 flagsB;
    s32 valA;
    s32 unusedB;
    char *objA;
    char *other;
    s32 valB;
    char *unusedPtr;

    node = ringStart;
    ringHead = ringStart;
    do
    {
        other = *((char **) (node + 0x58));
        if (other != NULL)
        {
            objA = *((char **) (node + 0x78));
            other = *((char **) (other + 0x78));
            flagsA = *((u8 *) (objA + 0xF));
            flagsB = *((u8 *) (objA + 0xE));
            valA = *((u8 *) (objA + 0x14));
            valB = *((u8 *) (other + 0x17));
            weightA = 1;
            if (flagsA < flagsB)
            {
                weightA = *((s16 *) (objA + 4)) + 1;
            }
            else if (flagsB != 0)
            {
                weightA = *((s16 *) (objA + 6)) + 1;
            }
            objA = *((char **) (*((char **) (node + 0x58)) + 0x78));
            flagsA = *((u8 *) (objA + 0xF));
            flagsB = *((u8 *) (objA + 0xE));
            weightB = 1;
            if (flagsA < flagsB)
            {
                weightB = *((s16 *) (objA + 6)) + 1;
            }
            else if (flagsB != 0)
            {
                weightB = *((s16 *) (objA + 4)) + 1;
            }
            valA = valA * weightA;
            valB = valB * weightB;
            avg = (valA + valB) / (weightA + weightB);
            *((u8 *) (*((char **) (node + 0x78)) + 0x14)) = (u8) avg;
            *((s8 *) (*((char **) (*((char **) (node + 0x58)) + 0x78)) + 0x17)) = (s8) avg;
        }
        node = *((char **) (node + 0x5C));
    } while ((node != ringHead) && (node != NULL));
}
