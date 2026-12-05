#include "common.h"

s32 cont_port_is_connected(s32, s32);
extern char gOrderState[];

/* Clears the four order slots at gOrderState+0x2394 (16 bytes each): the
 * first word, and the flag byte at +8 and +9. The +8 byte is set from whether
 * controller port i is connected. */
/* Clears the four order slots in gOrderState (16 bytes each): the first word and the flag byte at +9, and sets the +8 byte from whether controller port i is connected. */ void resetOrderSlots(void)
{
    u8 port;
    u32 n;

    n = 0;
    for (port = 0; port < 4; n = ++port) {
        *((s32 *) (gOrderState + 0x2394 + (port << 4))) = 0;
        *((s8 *) (gOrderState + 0x239C + (port << 4))) = cont_port_is_connected(port, 2);
        *((s8 *) (gOrderState + 0x239D + (port << 4))) = 0;
    }
}
