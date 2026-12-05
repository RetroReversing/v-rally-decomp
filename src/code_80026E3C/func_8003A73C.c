#include "common.h"

/* Copies the four state bytes (0x90-0x93) and the u16 at 0xE from the parent
 * object (pointer at offset 0), then sets or clears bit 4 of the flags word at 0x80
 * to match the parent's flags. */
/* Copies sprite state bytes and the u16 at 0xE from its parent, then mirrors the parent's flag bit 4 into the sprite's flags word. */ void spriteCopyParentState(void *sprite)
{
    u8 *parent;
    s32 clearFlag4Mask;
    s32 flags;

    parent = *(u8 **) sprite;
    *(u8 *) ((u8 *) sprite + 0x90) = *(u8 *) (parent + 0x90);
    *(u8 *) ((u8 *) sprite + 0x91) = *(u8 *) (parent + 0x91);
    *(u8 *) ((u8 *) sprite + 0x92) = *(u8 *) (parent + 0x92);
    clearFlag4Mask = ~4;
    *(u8 *) ((u8 *) sprite + 0x93) = *(u8 *) (parent + 0x93);
    parent = (u8 *) parent;
    *(u16 *) ((u8 *) sprite + 0xE) = *(u16 *) (parent + 0xE);
    if (*(s32 *) (parent + 0x80) & 4) {
        flags = *(s32 *) ((u8 *) sprite + 0x80) | 4;
    } else {
        flags = *(s32 *) ((u8 *) sprite + 0x80) & clearFlag4Mask;
    }
    *(s32 *) ((u8 *) sprite + 0x80) = flags;
}
